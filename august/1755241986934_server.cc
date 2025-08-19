#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
#include <nlohmann/json.hpp>

#include <arpa/inet.h>
#include <fcntl.h>

#include <map>
#include <string>

using json = nlohmann::json;

std::shared_ptr<spdlog::logger> logger_ptr;

struct ClientConnection {
    int conn_fd;
    std::string ip;
    unsigned short port;
};

int SetNonBlocking(int fd) {
    int flags = ::fcntl(fd, F_GETFL, 0);
    if (-1 == flags) {
        logger_ptr->error("文件描述符: {} 设置非阻塞失败", fd);
        return -1;
    }
    return ::fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void HandleSystemError(std::string_view what_str) {
    std::error_code ec{errno, std::system_category()};

    logger_ptr->critical(" [{}: {}]", what_str, ec.message());
    throw std::system_error{ec, what_str.data()};
}

sockaddr_in GetServerAddr(std::string_view ip, unsigned short port) {
    struct sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = ::htons(port);
    ::inet_pton(AF_INET, ip.data(), &(server_addr.sin_addr));

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("server");

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (-1 == listen_fd) {
        HandleSystemError("创建监听套接字失败");
    }

    sockaddr_in server_addr = GetServerAddr("127.0.0.1", 8080);
    int ret_code = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    if (0 != ret_code) {
        HandleSystemError("绑定失败");
    }

    ret_code = ::listen(listen_fd, 64);
    if (0 != ret_code) {
        HandleSystemError("监听失败");
    }

    std::map<int, ClientConnection> clients;

    SetNonBlocking(listen_fd);
    while (true) {
        //logger_ptr->info("非阻塞轮询");
        sockaddr_in clint_addr{};
        socklen_t len = sizeof(sockaddr_in);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&clint_addr), &len);
        if (-1 == conn_fd) {
            if (errno != EAGAIN && errno != EWOULDBLOCK) {
                logger_ptr->critical("无法接受客户端连接: {}", strerror(errno));
            }
        } else {
            ClientConnection c;
            c.conn_fd = conn_fd;
            c.port = ::ntohs(clint_addr.sin_port);
            char ip_buf[INET_ADDRSTRLEN];
            ::inet_ntop(AF_INET, &(clint_addr.sin_addr), ip_buf, INET_ADDRSTRLEN);
            c.ip = ip_buf;

            SetNonBlocking(conn_fd);
            clients[conn_fd] = c;
        }

        constexpr unsigned int kBufferSize = 1024;
        // 非阻塞轮询
        for (const auto& [fd, client] : clients) {
            char buffer[kBufferSize];

            // 读
            int recv_bytes = ::recv(fd, buffer, kBufferSize, 0);
            std::error_code ec{errno, std::system_category()};

            if (0 == recv_bytes) {
                clients.erase(fd);
                logger_ptr->info(" [{}:{}] 断开连接", client.ip, client.port);
            } else if (-1 == recv_bytes && (ec.value() != EAGAIN && ec.value() != EWOULDBLOCK)) {
                clients.erase(fd);
                logger_ptr->warn(" [{}:{}] 异常退出", client.ip, client.port);
            }
            if (recv_bytes > 0) {
                buffer[recv_bytes-1] = '\0';
                logger_ptr->info(buffer);
            }

            // 写
            // std::string msg = "Hello World!";
            //::send(fd, msg.data(), msg.size(), 0);
        }
    }
}
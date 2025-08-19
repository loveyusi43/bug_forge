#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

#include <cerrno>

#include <system_error>
#include <thread>

std::shared_ptr<spdlog::logger> logger_ptr;

constexpr unsigned int kBufferLength = 1024;

struct ClientConnection {
    int conn_fd;
    std::string ip;
    unsigned short port;
};

void HandleSystemError(std::string what_str) {
    std::error_code ec{errno, std::system_category()};
    logger_ptr->critical("{}: {}", what_str, ec.message());
    throw std::system_error(ec, what_str);
}

void HandleClient(ClientConnection client) {
    logger_ptr->info(" [{}:{}] 连接", client.ip, client.port);

    while(true) {
        char buffer[kBufferLength];
        int bytes_recive = ::recv(client.conn_fd, buffer, kBufferLength, 0);
        if (0 == bytes_recive) {
            logger_ptr->info(" [{}:{}] 主动断开", client.ip,client.port);
            break;
        }
        else if (-1 == bytes_recive) {
            ::close(client.conn_fd);
            HandleSystemError("客户端异常");
        }
        buffer[bytes_recive-1] = '\0';
        logger_ptr->info(" [{}:{}]#{}", client.ip, client.port, buffer);


        std::string msg = "ServerSay$Hello World!\n";
        ::send(client.conn_fd, msg.c_str(), msg.size(), 0);
    }

    ::close(client.conn_fd);
}

int main() {
    logger_ptr = spdlog::stdout_color_mt("server");

    int ret_num{int{}};
    std::string what_str{};

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (-1 == listen_fd) {
        HandleSystemError("建立监听套接字失败");
    }

    // 绑定
    std::string ip = "127.0.0.1";
    unsigned short port = 8080;
    struct sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = ::htons(port);
    ::inet_pton(AF_INET, ip.c_str(), &server_addr.sin_addr);
    ret_num = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    if (0 != ret_num) {
        HandleSystemError("绑定监听套接字失败");
    }

    // 监听
    ret_num = listen(listen_fd, 64);
    if (0 != ret_num) {
        HandleSystemError("监听失败");
    }
    logger_ptr->info(" [{}:{}] 服务器运行", ip, port);

    // std::vector<std::future<void>> tasks;
    while(true) {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &len);
        if (-1 == conn_fd) {
            std::error_code ec{errno, std::system_category()};
            logger_ptr->error("客户端连接异常: {}", ec.message());
            continue;
        }
        ClientConnection client;
        client.conn_fd = conn_fd;
        client.port = ::ntohs(client_addr.sin_port);

        char ip_buf[INET_ADDRSTRLEN];
        client.ip = ::inet_ntop(AF_INET, &(client_addr.sin_addr), ip_buf, INET_ADDRSTRLEN);
        client.ip = ip_buf;

        //HandleClient(client);
        //std::future<void> ret = std::async(std::launch::async, HandleClient, client);
        //tasks.emplace_back(std::async(std::launch::async, HandleClient, client));
        std::thread{HandleClient, client}.detach();
    }
}
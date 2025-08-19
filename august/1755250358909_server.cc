#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

std::shared_ptr<spdlog::logger> logger_ptr;

struct ClientConnection {
    int conn_fd;
    std::string ip;
    unsigned short port;
};

void ErrorHandling(const std::string& what_str) {
    std::error_code ec{errno, std::system_category()};
    logger_ptr->critical("{}: {}", what_str, ec.message());
    throw std::system_error(ec, what_str);
}

sockaddr_in GetServerSockAddr(const std::string& ip, unsigned short port) {
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = ::htons(port);
    if (1 != ::inet_pton(AF_INET, ip.data(), &(server_addr.sin_addr))) {
        ErrorHandling("无法创建server地址");
    }
    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("server");
    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (-1 == listen_fd) {
        ErrorHandling("创建监听套接字失败");
    }

    sockaddr_in server_addr = GetServerSockAddr("127.0.0.1", 8080);
    if (-1 == ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in))) {
        ErrorHandling("无法绑定套接字");
    }

    if (-1 == ::listen(listen_fd, 64)) {
        ErrorHandling("无法监听");
    }
    logger_ptr->info("server running {}:{}", "127.0.0.1", 8080);

    sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(sockaddr_in);
    int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
    if (-1 == conn_fd) {
        ErrorHandling("连接失败");
    }

    ClientConnection client;
    client.conn_fd = conn_fd;
    client.port = ::ntohs(client_addr.sin_port);
    char ip_buf[INET_ADDRSTRLEN];
    ::inet_ntop(AF_INET, &(client_addr.sin_addr), ip_buf, INET_ADDRSTRLEN);
    client.ip = ip_buf;
    logger_ptr->info(" [{}:{}] 连接", client.ip, client.port);

    std::string message = "Hello World!";
    ::send(conn_fd, message.c_str(), message.size(), 0);
    ::close(conn_fd);
    ::close(listen_fd);
}
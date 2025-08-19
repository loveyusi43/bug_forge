#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

std::shared_ptr<spdlog::logger> logger_ptr;

void ErrorHandling(std::string_view what_str) {
    std::error_code ec{errno, std::system_category()};

    logger_ptr->critical("{}: {}", what_str, ec.message());
    throw std::system_error(ec, what_str.data());
}

sockaddr_in GetServerSockAddr(std::string_view ip, unsigned short port) {
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = ::htons(port);
    ::inet_pton(AF_INET, ip.data(), &server_addr.sin_addr);

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("server");

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (-1 == listen_fd) {
        ErrorHandling("socket");
    }

    constexpr std::string_view ip = "127.0.0.1";
    constexpr unsigned short port = 8080;
    sockaddr_in server_addr = GetServerSockAddr(ip, port);
    int ret_code = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    if (-1 == ret_code) {
        ErrorHandling("bind");
    }

    ret_code = ::listen(listen_fd, 16);
    if (-1 == ret_code) {
        ErrorHandling("listen");
    }

    int conn_fd = ::accept(listen_fd, nullptr, nullptr);

    constexpr unsigned int kBufferSize = 1024;
    char msg[kBufferSize] = "Hello World!\n";
    for (std::size_t i = 0; i < ::strlen(msg); ++i) {
        ::send(conn_fd, msg+i, 1, 0);
    }

    ::close(conn_fd);
    ::close(listen_fd);
}
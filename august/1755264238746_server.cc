#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

std::shared_ptr<spdlog::logger> logger_ptr;

void ErrorHandling(std::string_view what_str, int ret_code) {
    if (-1 == ret_code) {
        std::error_code ec{errno, std::system_category()};
        logger_ptr->critical("{}: {}", what_str, ec.message());
        throw std::system_error{ec, what_str.data()};
    }
}

sockaddr_in GetServerAddr(const unsigned short& port) {
    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = ::htonl(INADDR_ANY);
    server_addr.sin_port = ::htons(port);
    //::inet_pton(AF_INET, INADDR_ANY, &server_addr.sin_addr);

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("server");

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("::socket", listen_fd);

    unsigned short port = 8080;
    sockaddr_in server_addr = GetServerAddr(port);
    int ret_code = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("::bind", ret_code);

    ret_code = ::listen(listen_fd, 5);
    ErrorHandling("::listen", ret_code);

    constexpr unsigned int kBufferSize = 1024U;
    for (int i = 0; i < 5; ++i) {
        sockaddr_in client_addr{};
        socklen_t client_addr_size = sizeof(sockaddr_in);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
        if (-1 == conn_fd) {
            logger_ptr->warn("连接失败");
            continue;
        }

        int str_len{};
        char buffer[kBufferSize]{};
        while((str_len = ::recv(conn_fd, buffer, kBufferSize, 0)) != 0) {
            ::send(conn_fd, buffer, str_len, 0);
        }
        ::close(conn_fd);
    }

    
    ::close(listen_fd);
}
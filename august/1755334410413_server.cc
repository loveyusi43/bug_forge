#include <spdlog/logger.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

std::shared_ptr<spdlog::logger> logger_ptr;

void ErrorHandling(std::string_view what_str, int ret_val) {
    if (-1 == ret_val) {
        std::error_code ec{errno, std::system_category()};
        logger_ptr->critical("{}: {}", what_str, ec.message());
        throw std::system_error{ec, what_str.data()};
    }
}

sockaddr_in GetServerAddr(unsigned short port) {
    sockaddr_in server_addr{
        .sin_family = AF_INET,
        .sin_port = ::htons(port),
        .sin_addr = {.s_addr = ::htonl(INADDR_ANY)},
        .sin_zero = 0
    };

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stdout_color_mt("server");
    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("1", listen_fd);

    int option = 1;
    ::setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));
    ::setsockopt(listen_fd, SOL_SOCKET, SO_REUSEPORT, &option, sizeof(option));

    sockaddr_in server_addr = GetServerAddr(8080);
    int ret_val = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("2", ret_val);

    ret_val = ::listen(listen_fd, 8);
    ErrorHandling("3", ret_val);

    int fd_max = listen_fd;

    fd_set fd_resds;
    FD_ZERO(&fd_resds);
    FD_SET(listen_fd, &fd_resds);

    constexpr unsigned int kBufferSize = 512;
    char buffer[kBufferSize]{};

    while(true) {
        fd_set substitute = fd_resds;
        int fd_num = ::select(fd_max+1, &substitute, nullptr, nullptr, nullptr);
        logger_ptr->info("有 {} 个文件就绪", fd_num);
        if (-1 == fd_num)
            break;
        if (0 == fd_num)
            continue;

        if (FD_ISSET(listen_fd, &substitute)) {
            // todo
            int conn_fd = ::accept(listen_fd, nullptr, nullptr);
            fd_max = std::max(conn_fd, fd_max);
            FD_SET(conn_fd, &fd_resds); // 连接
            FD_CLR(listen_fd, &substitute);
        }

        for (int i = 0; i < fd_max+1; ++i) {
            if (!FD_ISSET(i, &substitute)) {
                continue;
            }

            int str_len = ::recv(i, buffer, kBufferSize, 0);
            if (0 == str_len) {
                FD_CLR(i, &fd_resds); // 断开
                ::close(i);
            } else {
                //::send(i, buffer, str_len, 0);
                for (int j = 0; j < str_len; ++j) {
                    buffer[str_len-j] = '\0';
                    buffer[str_len-j-1] = '\n';
                    ::send(i, buffer, str_len-j, 0);
                }
            }
        }
    }

    ::close(listen_fd);
}
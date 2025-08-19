#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

#include <map>
#include <numeric>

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
    logger_ptr = spdlog::stderr_color_mt("server");

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("1", listen_fd);

    sockaddr_in server_addr = GetServerAddr(8080);
    int ret_val = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("2", ret_val);

    ret_val = ::listen(listen_fd, 8);
    ErrorHandling("3", ret_val);

    std::map<char, std::function<int(int, int)>> operator_action;
    operator_action['+'] = [](int x, int y){return x+y; };
    operator_action['-'] = [](int x, int y){return x-y; };
    operator_action['*'] = [](int x, int y){return x*y; };

    logger_ptr->info("server running...");
    while(true) {
        sockaddr_in client_addr;
        socklen_t client_addr_size = sizeof(sockaddr_in);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
        if (-1 == conn_fd) {
            logger_ptr->warn("无法连接客户端");
            continue;
        }
        char ip_buf[INET_ADDRSTRLEN]{};
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip_buf, INET_ADDRSTRLEN);
        unsigned short port = ::ntohs(client_addr.sin_port);
        logger_ptr->info(" [{}:{}] 连接", ip_buf, port);

        std::uint8_t total{};
        ::recv(conn_fd, &total, 1, 0);
        logger_ptr->info("total = {}", total);

        std::vector<int> nums(total);
        for (int i = 0; i < total; ++i) {
            std::int32_t n{};
            ::recv(conn_fd, &n, 4, 0);
            nums[i] = ::ntohl(n);
            logger_ptr->info("nums[{}] = {}", i, nums[i]);
        }

        char opetators{};
        ::recv(conn_fd, &opetators, 1, 0);
        logger_ptr->info("操作符: {}", opetators);

        int result = std::accumulate(nums.begin()+1, nums.end(), nums[0], operator_action[opetators]);
        logger_ptr->info("rseult = {}", result);
        result = ::htonl(result);
        ::send(conn_fd, &result, 4, 0);

        ::close(conn_fd);
    }
}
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

sockaddr_in GetServerAddr(unsigned short&& port) {
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = ::htonl(INADDR_ANY);
    server_addr.sin_port = ::htons(port);

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("server");

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("::socket", listen_fd);

    sockaddr_in server_addr = GetServerAddr(8080);
    int ret_val = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("::bind", ret_val);

    ret_val = ::listen(listen_fd, 8);
    ErrorHandling("::listen", ret_val);

    std::map<char, std::function<int(int, int)>> operater_action;
    operater_action['+'] = [](int x, int y){return x+y;};
    operater_action['-'] = [](int x, int y){return x-y;};
    operater_action['*'] = [](int x, int y){return x*y;};

    while(true) {
        sockaddr_in client_addr{};
        socklen_t client_addr_size = sizeof(sockaddr_in);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
        if (-1 == conn_fd) {
            logger_ptr->warn("无法建立连接");
            continue;
        }
        char ip_buf[INET_ADDRSTRLEN]{};
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip_buf, INET_ADDRSTRLEN);
        unsigned short port = ::ntohs(client_addr.sin_port);
        logger_ptr->info(" [{}:{}] 连接", ip_buf, port);

        std::uint8_t total{};
        ::recv(conn_fd, &total, 1, 0);
        logger_ptr->info("共{}个数", total);

        std::vector<int> nums(total);
        for(int i = 0; i < total; ++i) {
            std::uint32_t n{};
            ::recv(conn_fd, &n, 4, 0);
            nums[i] = ::ntohl(n);
            logger_ptr->info("nums[{}] = {}", i, nums[i]);
        }

        char operators{};
        ::recv(conn_fd, &operators, 1, 0);
        logger_ptr->info(operators);

        std::uint32_t result = std::accumulate(nums.begin()+1, nums.end(), nums[0], operater_action[operators]);
        logger_ptr->info("ans= {}", result);
        result = ::htonl(result);
        ::send(conn_fd, &result, 4, 0);

        ::close(conn_fd);
    }
}
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

#include <array>
#include <map>
#include <numeric>
#include <ranges>

std::shared_ptr<spdlog::logger> logger_ptr;

void ErrorHandling(std::string_view what_str, int ret_code) {
    if (-1 == ret_code) {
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
    int ret_code = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("::bind", ret_code);

    ret_code = ::listen(listen_fd, 8);
    ErrorHandling("::listen", ret_code);

    constexpr unsigned int kBufferSize = 1024;

    std::map<char, std::function<int(int, int)>> operator_actions;
    operator_actions['+'] = [](int x, int y){return x+y; };
    operator_actions['-'] = [](int x, int y){return x-y; };
    operator_actions['*'] = [](int x, int y){return x*y; };

    while(true) {
        // 接受客户端连接
        sockaddr_in client_addr{};
        socklen_t client_addr_size = sizeof(sockaddr_in);
        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_addr_size);
        if (-1 == conn_fd) {
            logger_ptr->critical("::accept = -1");
            continue;
        }
        char ip_buf[INET_ADDRSTRLEN]{};
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip_buf, INET_ADDRSTRLEN);
        unsigned short port = ::ntohs(client_addr.sin_port);
        logger_ptr->critical(" [{}:{}] 连接", ip_buf, port);

        // 读第1个字节，看有多少整数
        std::array<char, kBufferSize> buffer{};
        ::recv(conn_fd, buffer.data(), 1, 0);
        int total = std::stoi(buffer.data());

        // 读取所有整数,每个4字节
        std::vector<int> nums(total);
        for (int i = 0; i < total; ++i) {
            ::recv(conn_fd, buffer.data(), 4, 0);
            nums[i] = std::stoi(buffer.data());
        }

        // 读取最后一个操作,1字节
        ::recv(conn_fd, buffer.data(), 1, 0);
        char operators = buffer[0];

        // 返回答案, 4字节
        //int ret = std::accumulate(nums.begin()+1, nums.end(), nums[0], operator_actions[operators]);
        int ret = std::ranges::fold_left(nums, operator_actions[operators]);
        std::string result = std::to_string(ret);
        ::send(conn_fd, result.data(), 4, 0);

        ::close(conn_fd);
    }
}
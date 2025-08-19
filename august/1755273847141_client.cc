#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>

#include <array>
#include <iostream>
#include <fstream>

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
    logger_ptr = spdlog::stderr_color_mt("client");
    std::ifstream data{"./data.txt"};

    int conn_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in server_addr = GetServerAddr(8080);
    ::connect(conn_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));

    char total = '4';
    ::send(conn_fd,&total, 1, 0);
    
    std::vector<int> nums(4);
    for (int i = 0; i < 4; ++i) {
        std::cout << ">:";
        std::cin >> nums[i];
    }
    for (std::size_t i = 0; i < nums.size(); ++i) {
        std::string num = std::to_string(nums[i]);
        ::send(conn_fd, num.data(), 4, 0);
    }

    char operators = '-';
    std::cout << ">:";
    std::cin >> operators;
    ::send(conn_fd, &operators, 1, 0);

    char buffer[4+1]{};
    ::recv(conn_fd, buffer, 4, 0);

    logger_ptr->info("ans: {}", buffer);
}
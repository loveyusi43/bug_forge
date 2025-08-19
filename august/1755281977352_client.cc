#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <nlohmann/json.hpp>

#include <arpa/inet.h>

#include <fstream>

using json = nlohmann::json;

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
    //::inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    return server_addr;
}

int main() {
    std::ifstream in_file{"./data.json"};
    json data;
    in_file >> data;

    logger_ptr = spdlog::stderr_color_mt("client");

    int conn_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("::socker", conn_fd);

    sockaddr_in server_addr = GetServerAddr(8080);
    int ret_val = ::connect(conn_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("::connect", ret_val);

    std::size_t temp = data["total"].get<int>();
    std::uint8_t total = static_cast<std::uint8_t>(temp);
    ::send(conn_fd, &total, 1, 0);

    std::vector<int> nums = data["nums"].get<std::vector<int>>();
    if (temp != nums.size()) {
        throw std::runtime_error("数组错误");
    }

    for (int i = 0; i < total; ++i) {
        std::int32_t val = ::htonl(nums[i]);
        ::send(conn_fd, &val, 4, 0);
    }

    char op = data["operators"].get<std::string>()[0];
    ::send(conn_fd, &op, 1, 0);

    std::int32_t result{};
    ::recv(conn_fd, &result, 4, 0);
    result = ::ntohl(result);

    logger_ptr->info("ans: {}", result);
}
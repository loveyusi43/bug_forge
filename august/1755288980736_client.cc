#include <arpa/inet.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <fstream>
#include <nlohmann/json.hpp>

using josn = nlohmann::json;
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
        .sin_zero = 0};

    return server_addr;
}

int main() {
    logger_ptr = spdlog::stderr_color_mt("client");

    int conn_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    ErrorHandling("1", conn_fd);

    sockaddr_in server_addr = GetServerAddr(8080);
    int ret_val = ::connect(conn_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    ErrorHandling("2", ret_val);

    std::fstream file{"./data.json"};
    josn data;
    file >> data;

    std::uint8_t total = static_cast<std::uint8_t>(data["total"].get<int>());
    ::send(conn_fd, &total, 1, 0);

    std::vector<int> nums = data["nums"].get<std::vector<int>>();
    if (total != nums.size()) {
        throw std::runtime_error("数组错误");
    }
    for (int n : nums) {
        n = ::htonl(n);
        ::send(conn_fd, &n, 4, 0);
    }

    char opetators = data["opetators"].get<std::string>()[0];
    ::send(conn_fd, &opetators, 1, 0);

    std::int32_t result{};
    ::recv(conn_fd, &result, 4, 0);
    result = ::ntohl(result);

    logger_ptr->info("ans = {}", result);

    ::close(conn_fd);
}
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <asio.hpp>

int main() {
    std::shared_ptr<spdlog::logger> logger_ptr = spdlog::stderr_color_mt("client");

    asio::io_context context;
    asio::ip::tcp::socket sock{context};
    asio::ip::tcp::endpoint ep{asio::ip::make_address("127.0.0.1"), 8080};
    sock.connect(ep);

    std::error_code ec;

    uint8_t total = 4;
    asio::write(sock, asio::buffer(&total, 1), ec);

    std::vector<std::int32_t> nums = {17,2, 6, 7};
    for (const std::int32_t& n : nums) {
        std::int32_t net_num = ::htonl(n);
        asio::write(sock, asio::buffer(&net_num, 4), ec);
    }

    char op = '+';
    asio::write(sock, asio::buffer(&op, 1), ec);

    std::int32_t result{};
    asio::read(sock, asio::buffer(&result, 4), ec);
    result = ::ntohl(result);

    logger_ptr->info("答案={}", result);
}
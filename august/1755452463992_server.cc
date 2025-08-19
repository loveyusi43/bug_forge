#include <asio.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <numeric>
#include <map>

std::shared_ptr<spdlog::logger> logger_ptr;
std::map<char, std::function<int(int, int)>> op_actions{};
//op_actions['+'] = [](int x, int y){return x+y; };

void HandleClient(std::shared_ptr<asio::ip::tcp::socket> sock_ptr) {
    std::string addr = sock_ptr->remote_endpoint().address().to_string();
    logger_ptr->info("{} 连接", addr);
    std::error_code ec;

    uint8_t total;
    asio::read(*sock_ptr, asio::buffer(&total, 1), ec);

    std::vector<std::int32_t> nums(total);
    for (int i = 0; i < total; ++i) {
        std::int32_t net_num;
        asio::read(*sock_ptr, asio::buffer(&net_num, 4), ec);
        nums[i] = ::ntohl(net_num);
    }

    char op;
    asio::read(*sock_ptr, asio::buffer(&op, 1), ec);

    std::int32_t result = std::accumulate(nums.begin()+1, nums.end(), nums[0], op_actions[op]);
    std::int32_t net_result = ::htonl(result);
    asio::write(*sock_ptr, asio::buffer(&net_result, 4), ec);
}

int main() {
    op_actions['+'] = [](int x, int y) {return x+y; };
    op_actions['-'] = [](int x, int y) {return x-y; };
    op_actions['*'] = [](int x, int y) {return x*y; };

    logger_ptr = spdlog::stderr_color_mt("server");
    constexpr unsigned short port = 8080;
    asio::io_context context;
    asio::ip::tcp::acceptor waiter{context, asio::ip::tcp::endpoint{asio::ip::tcp::v4(), port}};
    logger_ptr->info("server running... port: {}", port);

    std::function<void(void)> do_accept;

    do_accept = [&] {
        std::shared_ptr<asio::ip::tcp::socket> sock_ptr = std::make_shared<asio::ip::tcp::socket>(context);

        waiter.async_accept(
            *sock_ptr,
            [=](std::error_code ec){
                // async_accept callback
                if (ec) {
                    logger_ptr->error("连接失败 {}: {}", ec.value(), ec.message());
                } else {
                    HandleClient(sock_ptr);
                }

                do_accept();
            }
        );
    };

    do_accept();
    context.run();
}
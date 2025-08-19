#include <asio.hpp>

#include <iostream>
#include <format>

void HandleClient(std::shared_ptr<asio::ip::tcp::socket> sock_ptr) {
    std::shared_ptr<std::array<char, 1024>> buffer_ptr = std::make_shared<std::array<char, 1024>>();

    sock_ptr->async_read_some(
        asio::buffer(*buffer_ptr),
        [=](std::error_code ec, std::size_t length){
            // async_read_some callback
            if (ec || length == 0) {
                return;
            }
            // 写回去
            asio::async_write(
                *sock_ptr,
                asio::buffer(*buffer_ptr, length),
                [=](std::error_code ec, std::size_t len){
                    // async_write callback
                    if (!ec && len > 0) {
                        for (std::size_t i = 0; i < len; ++i) {
                            asio::write(*sock_ptr, asio::buffer(*buffer_ptr, len-1-i));
                        }
                    } else {
                        HandleClient(sock_ptr);
                    }
                }
            );
        }
    );
}

int main() {
    asio::io_context io;
    asio::ip::tcp::acceptor waiter{io, asio::ip::tcp::endpoint{asio::ip::tcp::v4(), 8080}};
    std::cout << std::format("server running in port {}", 8080) << std::endl;

    std::function<void(void)> do_accept;

    do_accept = [&] {
        std::shared_ptr<asio::ip::tcp::socket> sock_ptr = std::make_shared<asio::ip::tcp::socket>(io);
        waiter.async_accept(
            *sock_ptr,
            [&, sock_ptr](std::error_code ec){
                // async_accept callback
                if (ec) {
                    std::cout << std::format("{}: {}", ec.value(), ec.message()) << std::endl;
                } else {
                    std::cout << sock_ptr->remote_endpoint() << " 连接" << std::endl;
                    HandleClient(sock_ptr);
                }
                do_accept();
            }
        );
    };

    do_accept();
    io.run();
}
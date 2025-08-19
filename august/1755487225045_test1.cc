#include "asio.hpp"

#include <iostream>

class Session : public std::enable_shared_from_this<Session> {
    asio::ip::tcp::socket sock_;
    std::array<char, 1024> data_{};

    void DoRead(void) {
        std::shared_ptr<Session> self{shared_from_this()};
        sock_.async_read_some(
            asio::buffer(data_),
            [this, self] (std::error_code ec, std::size_t length) {
                // async_read_some callback
                if (!ec && length) {
                    DoWrite(length);
                }
            }
        );
    }

    void DoWrite(std::size_t length) {
        std::shared_ptr<Session> self{shared_from_this()};
        asio::async_write(
            sock_,
            asio::buffer(data_, length),
            [self, this] (asio::error_code ec, std::size_t) {
                // async_write callback
                if (!ec) {
                    DoRead();
                }
            }
        );
    }
public:
    Session(asio::ip::tcp::socket&& sock) : sock_(std::move(sock)) {}
    //Session(asio::ip::tcp::socket sock) : sock_(std::move(sock)) {}
    void Start(void) {
        DoRead();
    }
};

int main() {
    asio::io_context context;
    asio::ip::tcp::acceptor accept_{context, asio::ip::tcp::endpoint{asio::ip::tcp::v4(), 8080}};

    std::function<void(void)> do_accept;

    do_accept = [&] {
        accept_.async_accept([&] (std::error_code ec, asio::ip::tcp::socket sock) {
            // async_accept callback
            if (ec) {
                std::cout << std::format("{}: {}", ec.value(), ec.message());
            } else {
                std::make_shared<Session>(std::move(sock))->Start();
            }

            do_accept();
        });
    };

    do_accept();
    context.run();
}
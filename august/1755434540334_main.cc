#include <asio.hpp>

#include <iostream>

void HandleAccept(std::shared_ptr<asio::ip::tcp::socket> sock_ptr) {
    auto buffer = std::make_shared<std::array<char, 1024>>();

    sock_ptr->async_read_some(
        asio::buffer(*buffer),
        [=] (asio::error_code ec, std::size_t length) {
            // async_read_some 回调函数
            if (!ec && length > 0) {
                asio::async_write(
                    *sock_ptr,
                    asio::buffer(*buffer, length),
                    [=] (asio::error_code ec2, std::size_t) {
                        //async_write 回调函数
                        if (!ec2) {
                            HandleAccept(sock_ptr);
                        }
                    }
                );
            }
        }
    );
}

int main() {
    asio::io_context io;
    asio::ip::tcp::acceptor waiter{io, asio::ip::tcp::endpoint{asio::ip::tcp::v4(), 8080}};
    std::cout << std::format("服务器运行端口: {}", 8080) << std::endl;

    std::function<void(void)> do_accept;

    do_accept = [&] {
        std::shared_ptr<asio::ip::tcp::socket> sock_ptr = std::make_shared<asio::ip::tcp::socket>(io);
        
        waiter.async_accept(
            *sock_ptr,
            [&, sock_ptr](asio::error_code ec){
                // async_accept callback
                if (ec) {
                    std::cout << "连接异常\n";
                } else {
                    //std::cout << std::format("{} 连接", sock_ptr->remote_endpoint()) << std::endl;
                    std::cout << sock_ptr->remote_endpoint() << "连接" << std::endl;
                    // 处理连接请求
                    HandleAccept(sock_ptr);
                }

                do_accept();
            }
        );
    };

    do_accept();
    io.run();
}
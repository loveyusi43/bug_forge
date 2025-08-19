#include "asio.hpp"

#include <iostream>
#include <format>

constexpr std::uint32_t kMaxLength = 512;;

class ChatClient {
    asio::io_context& context_;
    asio::ip::tcp::socket socket_;
public:
    ChatClient(asio::io_context& context, const asio::ip::tcp::endpoint& ep) :
    context_{context}, socket_{context_} {
        ;
    }
};

int main() {
    asio::io_context context;
    asio::ip::tcp::endpoint ep{asio::ip::make_address_v4("1270.0.1"), 8080};
    ChatClient client{context, ep};

    std::string line;

    while(std::getline(std::cin, line)) {
        ;
    }
}
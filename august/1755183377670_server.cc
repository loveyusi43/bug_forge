#include <spdlog/sinks/stdout_color_sinks.h>

#include <arpa/inet.h>
#include <unistd.h>

#include <string>
#include <array>
#include <thread>

std::shared_ptr<spdlog::logger> global_logger;

constexpr unsigned int kBufferSize = 1024;

struct ClientSock {
    int conn_fd;
    std::string ip;
    unsigned short port;
};

void HandleClient(ClientSock client) {
    std::array<char, kBufferSize> buffer{};

    while(true) {
        int bytes_received = ::recv(client.conn_fd, buffer.data(), kBufferSize, 0);
        if (bytes_received <= 0) {
            break;
        }
        buffer[bytes_received - 1] = '\0';

        //std::string log = std::format("{}:{}#{}", client.ip, client.port, buffer);
        //global_logger->log(spdlog::level::info, buffer);
        global_logger->info(" [{}:{}] #{}", client.ip, client.port, buffer.data());

        std::string ret_mes = "Hello World\n";
        ::send(client.conn_fd, ret_mes.c_str(), ret_mes.size(), 0);
    }

    ::close(client.conn_fd);
}

int main() {
    global_logger = spdlog::stdout_color_mt("server");
    global_logger->set_level(spdlog::level::debug);
    // global_logger->set_level(spdlog::level::off);

    int listen_fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    const char* ip = "127.0.0.1";
    int port = 8080;
    struct sockaddr_in server_addr{
        .sin_family = AF_INET,
        .sin_port = ::htons(port),
        .sin_addr = {.s_addr{::inet_addr(ip)}},
        .sin_zero = 0
    };

    int ret = ::bind(listen_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    if (ret != 0) {
        global_logger->critical("绑定失败");
        throw "绑定失败";
    }
    // global_logger->info("绑定 [{}:{}] ", ip, port);

    struct sockaddr_in bind_addr;
    std::memset(&bind_addr, 0, sizeof(sockaddr_in));
    socklen_t bind_addr_len = sizeof(sockaddr_in);
    ::getsockname(listen_fd, reinterpret_cast<sockaddr*>(&bind_addr), &bind_addr_len);
    server_addr.sin_port = ::ntohs(bind_addr.sin_port);
    global_logger->debug("绑定 [{}:{}] ", ip, ::ntohs(bind_addr.sin_port));

    ::listen(listen_fd, 1024);

    while(true) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(sockaddr_in); // 输入输出参数

        int conn_fd = ::accept(listen_fd, reinterpret_cast<sockaddr*>(&client_addr), &addr_len);

        ClientSock client;
        client.conn_fd = conn_fd;
        client.ip = ::inet_ntoa(client_addr.sin_addr);
        client.port = ntohs(client_addr.sin_port);

        //global_logger->log(spdlog::level::debug, conn_fd);
        global_logger->debug(" [{}:{}] 已连接, fd: {}", client.ip, client.port, conn_fd);

        std::thread{HandleClient, client}.detach();
    }
}
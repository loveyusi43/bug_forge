#include <arpa/inet.h>

#include <iostream>
#include <string>
#include <limits>

int main() {
    int sockfd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);



    // 绑定
    std::string ip = "127.0.0.1";
    int port = 8080;
    struct sockaddr_in server_addr{
        .sin_family = AF_INET,
        .sin_port = ::htons(port),
        .sin_addr = {.s_addr = ::inet_addr(ip.c_str())},
        .sin_zero = 0
    };
    // ::bind(sockfd, (sockaddr*)&server_addr, sizeof(sockaddr_in));
    ::bind(sockfd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
    // ::bind(sockfd, static_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));



    // 监听
    ::listen(sockfd, 1024);



    // 接受客户端连接
    while(true) {
        struct sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        // int connect_fd = ::accept(sockfd, (sockaddr*)&client_addr, &client_len);
        int connect_fd = ::accept(sockfd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);

        char buf[1024] = {0};
        ::recv(connect_fd, buf, 1024, 0);
    }

    // ::close(sockfd);
}
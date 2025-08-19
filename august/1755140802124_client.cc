#include <arpa/inet.h>

#include <iostream>

int main() {
    int sockfd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    const char* ip = "127.0.0.1";
    unsigned short port = 8080;
    struct sockaddr_in server_addr {
        .sin_family = AF_INET,
        .sin_port = ::htons(port),
        .sin_addr = {.s_addr = {::inet_addr(ip)}},
        .sin_zero = 0
    };
    ::connect(sockfd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(sockaddr_in));
}
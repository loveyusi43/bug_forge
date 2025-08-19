#include <arpa/inet.h>
#include <unistd.h>

#include <cstring>

#include <string>

int main() {
    std::string ip = "127.0.0.1";
    unsigned short port = 8080;
    struct sockaddr_in server_addr;
    ::memset(&server_addr, 0, sizeof(sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = ::htons(port);
    ::inet_pton(AF_INET, ip.c_str(), &server_addr.sin_addr);
    socklen_t len = sizeof(sockaddr_in);

    while(true) {
        int fd = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        int conn_fd = ::connect(fd, reinterpret_cast<sockaddr*>(&server_addr), len);
        char buffer[1024] = "Hello World!";
        ::send(conn_fd, buffer, ::strlen(buffer), 0);
        //::close(conn_fd);
        //::close(fd);
    }
}
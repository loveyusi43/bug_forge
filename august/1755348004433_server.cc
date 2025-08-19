#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <fcntl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// 定义消息类型常量
constexpr const char* MSG_TYPE_MESSAGE = "message";
constexpr const char* MSG_TYPE_SYSTEM = "system";

// 创建监听socket
int create_server_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5) < 0) {
        perror("listen failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << port << std::endl;
    return sock;
}

// 广播消息给所有客户端（排除发送者）
void broadcast_message(const std::vector<int>& clients, int sender_fd, const json& message) {
    std::string msg_str = message.dump() + '\n'; // 添加分隔符
    
    for (int client : clients) {
        if (client != sender_fd) {
            send(client, msg_str.c_str(), msg_str.size(), 0);
        }
    }
}

int main() {
    const int PORT = 8080;
    int server_fd = create_server_socket(PORT);
    
    fd_set master_set;
    FD_ZERO(&master_set);
    FD_SET(server_fd, &master_set);
    int max_fd = server_fd;
    
    std::vector<int> client_fds;
    std::map<int, std::string> client_names; // 存储客户端名称

    while (true) {
        fd_set read_set = master_set;
        if (select(max_fd + 1, &read_set, nullptr, nullptr, nullptr) < 0) {
            perror("select error");
            continue;
        }

        // 检查新连接
        if (FD_ISSET(server_fd, &read_set)) {
            sockaddr_in client_addr{};
            socklen_t addr_len = sizeof(client_addr);
            int client_fd = accept(server_fd, (sockaddr*)&client_addr, &addr_len);
            
            if (client_fd < 0) {
                perror("accept failed");
            } else {
                // 设置非阻塞模式
                int flags = fcntl(client_fd, F_GETFL, 0);
                fcntl(client_fd, F_SETFL, flags | O_NONBLOCK);

                FD_SET(client_fd, &master_set);
                client_fds.push_back(client_fd);
                client_names[client_fd] = "User" + std::to_string(client_fd);
                
                if (client_fd > max_fd) max_fd = client_fd;
                
                // 发送欢迎消息
                json welcome_msg;
                welcome_msg["type"] = MSG_TYPE_SYSTEM;
                welcome_msg["content"] = "Welcome to the chat!";
                send(client_fd, welcome_msg.dump().c_str(), welcome_msg.dump().size(), 0);
                
                // 通知其他用户
                json sys_msg;
                sys_msg["type"] = MSG_TYPE_SYSTEM;
                sys_msg["content"] = client_names[client_fd] + " joined the chat";
                broadcast_message(client_fds, client_fd, sys_msg);
                
                std::cout << "New client connected: " << client_fd << std::endl;
            }
        }

        // 检查客户端消息
        for (auto it = client_fds.begin(); it != client_fds.end(); ) {
            int fd = *it;
            if (FD_ISSET(fd, &read_set)) {
                char buffer[1024];
                ssize_t bytes_read = recv(fd, buffer, sizeof(buffer) - 1, 0);
                
                if (bytes_read <= 0) { // 客户端断开
                    close(fd);
                    FD_CLR(fd, &master_set);
                    
                    // 通知其他用户
                    json sys_msg;
                    sys_msg["type"] = MSG_TYPE_SYSTEM;
                    sys_msg["content"] = client_names[fd] + " left the chat";
                    broadcast_message(client_fds, fd, sys_msg);
                    
                    client_names.erase(fd);
                    it = client_fds.erase(it);
                    std::cout << "Client disconnected: " << fd << std::endl;
                    continue;
                } else { // 处理消息
                    buffer[bytes_read] = '\0';
                    try {
                        json msg = json::parse(buffer);
                        
                        if (msg["type"] == MSG_TYPE_MESSAGE) {
                            // 构造完整消息
                            json full_msg;
                            full_msg["type"] = MSG_TYPE_MESSAGE;
                            full_msg["sender"] = client_names[fd];
                            full_msg["content"] = msg["content"];
                            
                            // 广播给所有客户端
                            broadcast_message(client_fds, fd, full_msg);
                        }
                    } catch (const json::parse_error& e) {
                        std::cerr << "JSON parse error: " << e.what() << std::endl;
                    }
                }
            }
            ++it;
        }
    }
    
    close(server_fd);
    return 0;
}
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <nlohmann/json.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <fcntl.h> // 添加fcntl.h头文件

using namespace ftxui;
using json = nlohmann::json;

// 消息类型常量
constexpr const char* MSG_TYPE_MESSAGE = "message";
constexpr const char* MSG_TYPE_SYSTEM = "system";

class ChatClient {
public:
    ChatClient(const std::string& server_ip, int port, const std::string& username)
        : server_ip_(server_ip), port_(port), username_(username), connected_(false) {}
    
    ~ChatClient() {
        if (connected_) {
            close(sockfd_);
        }
    }
    
    bool connectToServer() {
        sockfd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd_ < 0) {
            last_error_ = "Socket creation failed";
            return false;
        }
        
        sockaddr_in serv_addr{};
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port_);
        
        if (inet_pton(AF_INET, server_ip_.c_str(), &serv_addr.sin_addr) <= 0) {
            last_error_ = "Invalid address/Address not supported";
            close(sockfd_);
            return false;
        }
        
        // 修复连接检查语法
        if (connect(sockfd_, (sockaddr*)&serv_addr, sizeof(serv_addr))) {
            last_error_ = "Connection failed";
            close(sockfd_);
            return false;
        }
        
        // 设置非阻塞模式
        int flags = fcntl(sockfd_, F_GETFL, 0);
        fcntl(sockfd_, F_SETFL, flags | O_NONBLOCK);
        
        connected_ = true;
        
        // 发送用户名给服务器
        json join_msg;
        join_msg["type"] = "join";
        join_msg["username"] = username_;
        std::string msg_str = join_msg.dump() + '\n';
        send(sockfd_, msg_str.c_str(), msg_str.size(), 0);
        
        return true;
    }
    
    void startUI() {
        auto screen = ScreenInteractive::Fullscreen();
        
        // 消息输入框
        std::string message_input;
        Component input_box = Input(&message_input, "Type your message...");
        
        // 消息列表组件
        Component message_list = Renderer([&] {
            Elements elements;
            for (const auto& msg : messages_) {
                // 系统消息（黄色）
                if (msg["type"] == MSG_TYPE_SYSTEM) {
                    elements.push_back(text(msg["content"].get<std::string>()) | color(Color::Yellow));
                } 
                // 自己发送的消息（绿色）
                else if (msg["sender"] == username_) {
                    elements.push_back(hbox(text("[" + msg["sender"].get<std::string>() + "]: "), 
                                          text(msg["content"].get<std::string>()) | bold | color(Color::Green)));
                }
                // 其他人发送的消息（白色）
                else {
                    elements.push_back(hbox(text("[" + msg["sender"].get<std::string>() + "]: "), 
                                          text(msg["content"].get<std::string>())));
                }
                elements.push_back(separator());
            }
            return vbox(elements) | frame | vscroll_indicator | flex;
        });
        
        // 发送按钮
        Component send_button = Button("Send", [&] {
            if (!message_input.empty()) {
                sendMessage(message_input);
                message_input.clear();
            }
        }, ButtonOption::Animated());
        
        // 整体布局
        Component chat_container = Container::Vertical({
            message_list,
            Container::Horizontal({
                input_box,
                send_button,
            })
        });
        
        // 渲染函数
        auto renderer = Renderer(chat_container, [&] {
            return vbox({
                text("Chat Room - " + username_) | bold | center,
                separator(),
                chat_container->Render() | flex,
                separator(),
                text("Connected to " + server_ip_ + ":" + std::to_string(port_)) | color(Color::GrayDark),
                text("Press ESC to exit") | color(Color::GrayDark)
            }) | border;
        });
        
        // 后台接收线程
        std::thread receiver_thread([&] {
            char buffer[4096];
            std::string data_accumulator;
            
            while (connected_) {
                ssize_t bytes_read = recv(sockfd_, buffer, sizeof(buffer) - 1, 0);
                
                if (bytes_read <= 0) {
                    if (errno != EAGAIN && errno != EWOULDBLOCK) {
                        json disconnect_msg;
                        disconnect_msg["type"] = MSG_TYPE_SYSTEM;
                        disconnect_msg["content"] = "Disconnected from server";
                        addMessage(disconnect_msg);
                        connected_ = false;
                        screen.ExitLoopClosure()();
                        break;
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    continue;
                }
                
                buffer[bytes_read] = '\0';
                data_accumulator += buffer;
                
                // 处理完整消息（以换行符分隔）
                size_t pos;
                while ((pos = data_accumulator.find('\n')) != std::string::npos) {
                    std::string message_str = data_accumulator.substr(0, pos);
                    data_accumulator.erase(0, pos + 1);
                    
                    if (!message_str.empty()) {
                        try {
                            json msg = json::parse(message_str);
                            addMessage(msg);
                            screen.PostEvent(Event::Custom);
                        } catch (const json::parse_error& e) {
                            // 忽略解析错误
                        }
                    }
                }
            }
        });
        
        // 设置退出事件
        renderer |= CatchEvent([&](Event event) {
            if (event == Event::Escape) {
                screen.Exit();
                return true;
            }
            return false;
        });
        
        // 运行UI主循环
        screen.Loop(renderer);
        
        // 清理
        if (receiver_thread.joinable()) {
            receiver_thread.join();
        }
    }
    
    const std::string& getLastError() const { return last_error_; }

private:
    void sendMessage(const std::string& content) {
        if (!connected_) return;
        
        json msg;
        msg["type"] = MSG_TYPE_MESSAGE;
        msg["content"] = content;
        
        std::string msg_str = msg.dump() + '\n';
        send(sockfd_, msg_str.c_str(), msg_str.size(), 0);
        
        // 本地显示自己发送的消息
        msg["sender"] = username_;
        addMessage(msg);
    }
    
    void addMessage(const json& msg) {
        messages_.push_back(msg);
        // 限制消息历史长度
        if (messages_.size() > 100) {
            messages_.erase(messages_.begin());
        }
    }
    
    int sockfd_;
    std::string server_ip_;
    int port_;
    std::string username_;
    bool connected_;
    std::string last_error_;
    std::vector<json> messages_;
};

int main() {
    std::string server_ip, username;
    
    // 获取服务器地址
    std::cout << "Enter server IP [default: 127.0.0.1]: ";
    std::getline(std::cin, server_ip);
    if (server_ip.empty()) server_ip = "127.0.0.1";
    
    // 获取用户名
    std::cout << "Enter your username: ";
    std::getline(std::cin, username);
    if (username.empty()) username = "Guest";
    
    // 创建客户端
    ChatClient client(server_ip, 8080, username);
    
    // 连接服务器
    if (!client.connectToServer()) {
        std::cerr << "Connection error: " << client.getLastError() << std::endl;
        return 1;
    }
    
    // 启动UI
    client.startUI();
    
    return 0;
}
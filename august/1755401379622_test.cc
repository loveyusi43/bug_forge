#include <ftxui/dom/elements.hpp>  // DOM元素（文本、布局等）
#include <ftxui/screen/screen.hpp> // 屏幕渲染
#include <ftxui/component/component.hpp> // 交互组件
#include <ftxui/component/screen_interactive.hpp> // 交互式屏幕
#include <thread> // 用于延迟

using namespace ftxui;

int main() {
    // 创建交互式屏幕
    auto screen = ScreenInteractive::FitComponent();
    
    // 状态变量
    int counter = 0;
    std::string message = "欢迎使用FTXUI!";
    
    // 1. 创建组件
    // 增加按钮
    auto increment_button = Button("增加", [&] {
        counter++;
        message = "已增加计数";
    });
    
    // 减少按钮
    auto decrement_button = Button("减少", [&] {
        if (counter > 0) counter--;
        message = "已减少计数";
    });
    
    // 重置按钮
    auto reset_button = Button("重置", [&] {
        counter = 0;
        message = "计数器已重置";
    });
    
    // 退出按钮
    auto quit_button = Button("退出", [&] {
        screen.Exit();
    });
    
    // 2. 组合组件
    auto buttons_container = Container::Horizontal({
        increment_button,
        decrement_button,
        reset_button,
        quit_button
    });
    
    // 3. 创建渲染器 - 将状态和组件转换为UI元素
    auto renderer = Renderer(buttons_container, [&] {
        // 创建UI元素
        auto counter_text = text("计数器: " + std::to_string(counter)) | bold | color(Color::Green);
        
        // 创建进度条样式
        float progress = counter / 20.0f;
        if (progress > 1.0f) progress = 1.0f;
        
        // 构建UI布局
        return vbox({
            // 标题
            text("FTXUI 入门示例") | bold | hcenter | color(Color::BlueLight),
            separator(),
            
            // 计数器显示
            hbox({
                counter_text,
                filler(),
                text("最大值: 20") | color(Color::GrayDark)
            }),
            
            // 进度条
            gauge(progress) | color(Color::YellowLight),

            quit_button->Render(),
            
            separator(),
            
            // 按钮区域
            vbox({
                hbox({
                    increment_button->Render() | flex,
                    decrement_button->Render() | flex
                }),
                hbox({
                    reset_button->Render() | flex,
                    quit_button->Render() | flex
                })
            }),
            
            separator(),
            
            // 状态消息
            text(message) | color(Color::Cyan) | hcenter,
            
            // 底部信息
            filler(),
            separator(),
            text("方向键导航 | Enter选择 | ESC退出") | color(Color::GrayDark) | hcenter
        }) | border | borderStyled(DOUBLE) | bgcolor(Color::Black) | color(Color::White);
    });
    
    // 4. 添加键盘快捷键
    auto main_component = CatchEvent(renderer, [&](Event event) {
        if (event == Event::Escape) {
            screen.Exit();
            return true;
        }
        return false;
    });
    
    // 5. 启动UI循环
    screen.Print();
    screen.Loop(main_component);
    
    // 程序退出前显示感谢信息
    auto thank_you = vbox({
        text("感谢使用FTXUI!") | bold | hcenter | color(Color::Green),
        text(""),
        text("请在终端中探索更多功能") | hcenter,
        text("")
    }) | border | borderStyled(ROUNDED) | center;
    
    // Screen::Clear();
    // Render(Screen::TerminalOutput(), thank_you);
    // Screen::TerminalOutput().Print();
    
    return 0;
}
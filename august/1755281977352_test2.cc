#include <fstream>
#include <ranges>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iostream>

int main() {
    // 一次性读取整个文件
    std::ifstream file("data.txt");
    std::string line1, line2;
    std::getline(file, line1);
    std::getline(file, line2);
    
    // 直接转换第一行
    uint8_t total = static_cast<uint8_t>(std::stoi(line1));
    
    // 使用字符串流直接读取第二行
    std::istringstream iss(line2);
    auto numbers = std::ranges::istream_view<int>(iss) | 
                   std::ranges::to<std::vector>();
    
    // 输出结果
    std::cout << "Total: " << static_cast<int>(total) << "\nNumbers: ";
    for (int n : numbers) std::cout << n << " ";
    
    return 0;
}
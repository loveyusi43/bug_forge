#include <fstream>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iostream>

int main() {
    std::ifstream file("data.txt");
    
    // 读取第一行
    int tmp; // 使用更大类型避免范围问题
    file >> tmp;
    uint8_t total = tmp; // 隐式转换
    
    // 跳过换行符
    file.ignore();
    
    // 读取第二行
    std::string line;
    std::getline(file, line);
    std::istringstream iss(line);
    
    // 直接读取到 vector
    std::vector<int> numbers;
    int num;
    while (iss >> num) {
        numbers.push_back(num);
    }
    
    // 输出结果
    std::cout << "Total: " << static_cast<int>(total) << "\nNumbers: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;
    
    return 0;
}
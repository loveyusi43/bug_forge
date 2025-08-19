#include <iostream>
#include <limits>
#include <string>

struct Slice {
    int start = 0;
    int end = 0;  // 切片终点（不包含）
    int step = 1;
    // bool empty = true;  // 默认不打印
};

Slice parseSlice(const std::string& s, int total_size) {
    Slice slice;
    if (s.empty() || s.find(':') == std::string::npos)
        return slice;  // 没有冒号，不打印
    // slice.empty = false;

    size_t first_colon = s.find(':');
    size_t second_colon = s.find(':', first_colon + 1);

    auto parseIndex = [&](const std::string& str) -> int {
        if (str.empty())
            return std::numeric_limits<int>::max();  // 标记为未指定
        int idx = std::stoi(str);
        if (idx < 0)
            idx += total_size;  // 支持负数
        return idx;
    };

    int start_val = std::numeric_limits<int>::max(), end_val = std::numeric_limits<int>::max();
    int step_val = 1;

    if (second_colon == std::string::npos) {
        // 一个冒号，如 ":4" 或 "3:"
        std::string start_str = s.substr(0, first_colon);
        std::string end_str = s.substr(first_colon + 1);
        start_val = parseIndex(start_str);
        end_val = parseIndex(end_str);
    } else {
        // 两个冒号，如 "1:10:2" 或 "::" 或 "::-1"
        std::string start_str = s.substr(0, first_colon);
        std::string end_str = s.substr(first_colon + 1, second_colon - first_colon - 1);
        std::string step_str = s.substr(second_colon + 1);

        start_val = parseIndex(start_str);
        end_val = parseIndex(end_str);
        if (!step_str.empty())
            step_val = std::stoi(step_str);
    }

    slice.step = step_val;

    // 设置默认值
    if (slice.step > 0) {
        slice.start = (start_val == std::numeric_limits<int>::max()) ? 0 : start_val;
        slice.end = (end_val == std::numeric_limits<int>::max()) ? total_size : end_val;
    } else if (slice.step < 0) {
        slice.start = (start_val == std::numeric_limits<int>::max()) ? total_size - 1 : start_val;
        slice.end = (end_val == std::numeric_limits<int>::max()) ? -1 : end_val;
    } else {
        throw std::invalid_argument("slice step cannot be zero");
    }

    return slice;
}

std::string GetSubString(std::string_view str, const Slice& slice) {
    std::string result;

    if (slice.step > 0) {
        for (int i = slice.start; i < slice.end; i += slice.step) {
            if (i >= 0 && i < (int)str.size())
                result.push_back(str[i]);
        }
    } else {
        for (int i = slice.start; i > slice.end; i += slice.step) {
            if (i >= 0 && i < (int)str.size())
                result.push_back(str[i]);
        }
    }

    return result;
}

int main() {
    std::string text = "Hello, World!";
    Slice slice;

    slice = parseSlice("2:5", text.size());
    std::cout << GetSubString(text, slice) << std::endl;  // !dlroW ,olleH

    slice = parseSlice(":5", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("7:", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice(":", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("-6:", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice(":-7", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("-8:-1", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("::2", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("1::3", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("::-1", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("::-2", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    text = "Python";

    slice = parseSlice("2:10", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("-10:3", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("10:", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    text = "abcdefghij";

    slice = parseSlice("1:8:2", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("5:2:-1", text.size());
    std::cout << GetSubString(text, slice) << std::endl;

    slice = parseSlice("7:1:-2", text.size());
    std::cout << GetSubString(text, slice) << std::endl;
}

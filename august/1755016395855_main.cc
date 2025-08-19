#include <iostream>
#include <cstring>
#include <utility>

class MyString {
private:
    size_t length_;
    char* data_;
public:
    // 构造函数
    MyString(const char* s = "") :
    length_{std::strlen(s)}, data_{new char[length_+1]} {
        std::strcpy(data_, s);
        std::cout << "构造: " << data_ << std::endl;
    }
    
    // 析构函数
    ~MyString() {
        if (data_) {
            std::cout << "析构: " << data_ << "\n";
        } else {
            std::cout << "析构: 空对象\n";
        }
        delete[] data_;
    }



    // 拷贝构造
    MyString(const MyString& other) :
    length_{other.length_}, data_{new char[length_+1]} {
        std::strcpy(data_, other.data_);

        std::cout << "拷贝构造: 从 " << other.data_ << " → " << data_ << "\n";
    }

    // 拷贝赋值
    MyString& operator=(const MyString& other) {
        if (this == &other) {return *this; }

        length_ = other.length_;
        delete[] data_;
        data_ = new char[length_+1];
        std::strcpy(data_, other.data_);

        std::cout << "拷贝赋值: 从 " << other.data_ << " → " << data_ << "\n";

        return *this;
    }

    // 移动构造
    MyString(MyString&& other) :
    length_{other.length_}, data_{other.data_} {
        other.data_ = nullptr;
        other.length_ = 0;

        std::cout << "移动构造: 接管资源\n";
    }

    // 移动赋值
    MyString& operator=(MyString&& other) {
        if (this == &other) {return *this; }
        
        length_ = other.length_;
        delete[] data_;
        data_ = other.data_;

        other.length_ = 0;
        other.data_ = nullptr;

        std::cout << "移动赋值: 接管资源\n";

        return *this;
    }
};

int main() {
    MyString s1 = "hello world";
    MyString s2{s1};
    s2 = std::move(s1);
}
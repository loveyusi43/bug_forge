#include <iostream>
#include <string>

 int func(int x) {
       if (x > 0) {
           return 1;
       }
       // 当x<=0时，没有return语句，但函数应返回int
   }

int main() {
    const char* s1 = "abcd";
    char s2[] = "efgh";
    s1 = s2;

    std::cout << s1 << std::endl;
    std::cout << s2 << std::endl;
}
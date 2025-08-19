#include <iostream>
#include <vector>
#include <iomanip>

int n = 4;

std::vector<std::vector<int>> v2d(n, std::vector<int>(n, 0));

void dfs(int x, int y, int k) {
    v2d[x][y] = k++;

    if (y+1 < n && v2d[x][y+1] == 0) {
        dfs(x, y+1, k);
    }
    if (x+1 < n && v2d[x+1][y] == 0) {
        dfs(x+1, y, k);
    }
    if (y-1 >= 0 && v2d[x][y-1] == 0) {
        dfs(x, y-1, k);
    }
    if (x-1 >= 0 && v2d[x-1][y] == 0) {
        dfs(x-1, y, k);
    }
}

int main() {
    dfs(2, 3, 1);

    std::cout << std::right << std::setfill('0');
    for (const std::vector<int>& v : v2d) {
        for (int num : v) {
            std::cout << std::setw(2) << num << ' ';
        }
        std::cout << std::endl;
    }
    std::cout.clear();
}
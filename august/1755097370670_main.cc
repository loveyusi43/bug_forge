#include <iostream>
#include <vector>
#include <stdexcept>
#include <random>

std::mt19937_64 gen{std::random_device{}()};
std::uniform_int_distribution<int> dis{0, 10};

std::vector<std::vector<int>> Multiplication(const std::vector<std::vector<int>>& va, const std::vector<std::vector<int>>& vb) {
    int m = va.size();
    int n = va[0].size();
    int n_ = vb.size();
    int p = vb[0].size();
    if (n != n_) {
        throw std::invalid_argument("1列不等于2行");
    }


    std::vector<std::vector<int>> reslut(m, std::vector<int>(p, 0));

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < p; ++j) {
            int sum = 0;
            for (int k = 0; k < n; ++k) {
                sum += va[i][k]*vb[k][j];
            }
            reslut[i][j] = sum;
        }
    }

    return reslut;
}

std::vector<std::vector<int>> MatrixGenerator(int row, int col) {
    std::vector<std::vector<int>> reslut(row, std::vector<int>(col, 0));

    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            reslut[i][j] = dis(gen);
        }
    }

    return reslut;
}

int main() {
    std::vector<std::vector<int>> v1 = {
        {1,2,3},
        {4,5,6}
    };
    std::vector<std::vector<int>> v2 = {
        {7,8},
        {9,10},
        {11,12},
        {2,3}
    };

    std::vector<std::vector<int>> c = Multiplication(MatrixGenerator(50000, 205), MatrixGenerator(205, 9900));


    for (const auto& row : c) {
        for (const auto& col: row) {
            std::cout << col << " ";
        }
        std::cout << std::endl;
    }
}
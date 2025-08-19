#include <iostream>
#include <vector>
#include <string>
#include <format>
#include <memory>
#include <chrono>

class NQueensSolver {
public:
    NQueensSolver() {
        result_ = std::make_unique<std::vector<std::vector<std::string>>>();
    }

private:
    // std::vector<std::vector<std::string>> result_;
    std::unique_ptr<std::vector<std::vector<std::string>>> result_;
    std::vector<std::string> board_;
    int dimensions_;
    std::vector<int> d;

    bool IsLegal(int row, int col) {
        bool judge = true;
        for (int i = 0; i < row; ++i) {
            if (d[i] == col) {
                judge = false;
                break;
            }

            if (i+d[i] == row+col) {
                judge = false;
                break;
            }
            if (i-d[i] == row-col) {
                judge = false;
                break;
            }
        }
        return judge;
    }

    void Init(int n) {
        dimensions_ = n;
        result_->clear();
        board_.resize(dimensions_, std::string(dimensions_, '.'));
        d.resize(dimensions_);
    }

    void SearchChild(int row) {
        if (row == dimensions_) {
            result_->push_back(board_);
            return;
        }

        for (int col = 0; col < dimensions_; ++col) {
            if (IsLegal(row, col)) {
                d[row] = col;
                board_[row][col] = 'Q';
                SearchChild(row+1);
                board_[row][col] = '.';
            }
        }
    }

public:
    std::vector<std::vector<std::string>> Solver(int n) {
        Init(n);
        SearchChild(0);
        return *result_;
    }
};

void PrintSovler(std::size_t n, const std::vector<std::vector<std::string>>& reslut) {
    n = std::min(reslut.size(), n);

    for (int i = 0; i < n; ++i) {
        for (const std::string& line : reslut[i]) {
            std::cout << line << std::endl;
        }
        std::cout << "\n*************" << std::endl;
    }
}

int main(int argc, char** argv) {
    NQueensSolver calculator;
    int N = std::stoi(argv[1]);

    std::int64_t start = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    std::vector<std::vector<std::string>> reslut = calculator.Solver(N);
    std::int64_t end = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    
    PrintSovler(std::stoi(argv[2]), reslut);

    std::cout << std::format("{}皇后共有{}个解, 求解耗时: {}s", N, reslut.size(), (end-start)/1000.) << std::endl;
}
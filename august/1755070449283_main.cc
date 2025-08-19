#include <SFML/Graphics.hpp>

#include <vector>
#include <cmath>

class Game {
public:
    Game() :
    window_{sf::VideoMode{sf::Vector2u{800u, 600u}}, ""},
    grid_(1000, std::vector<bool>(1000, false)) {
        window_.setVerticalSyncEnabled(true);
        //window_.setFramerateLimit(120);
        window_.setPosition(sf::Vector2i{0, 0});

        grid_[30][50] = true;
        grid_[31][51] = true;
        grid_[32][49] = true;
        grid_[32][50] = true;
        grid_[32][51] = true;
        grid_[0][0] = true;
    }

    void Run(void) {
        sf::Clock clock;
        while (window_.isOpen()) {
            HandleEvent();
            float dt = clock.restart().asSeconds();
            Update(dt);
            Render();
        }
    }

private:
    void GameOfLife(std::vector<std::vector<bool>>& board) {
        static std::vector<std::vector<int>> directions = {
            {1, 1}, {-1, -1}, {1, -1}, {-1, 1},
            {1, 0}, {0, 1}, {-1, 0}, {0, -1}
        };

        std::vector<std::vector<bool>> copy_board{board};
        for (std::size_t i = 0; i < board.size(); ++i) {
            for (std::size_t j = 0; j < board[0].size(); ++j) {
                int live_count = 0;
                for (const std::vector<int>& dir : directions) {
                    std::size_t x = i+dir[0];
                    std::size_t y = j+dir[1];

                    if (x < board.size() &&
                        y < board[0].size() &&
                        copy_board[x][y]) {
                        ++live_count;
                    }
                }
                if (live_count < 2 || live_count > 3) {
                    board[i][j] = false;
                } else if (live_count == 3) {
                    board[i][j] = true;
                }
            }
        }
    }

    void HandleEvent(void) {
        while (const std::optional event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window_.close();
            }

            else if (const sf::Event::MouseWheelScrolled* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                float zoom_factor = wheel->delta > 0 ? 0.9f : 1.1f;
                view_.zoom(zoom_factor);
            }
            else if (const sf::Event::MouseButtonPressed* mouse_btn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse_btn->button == sf::Mouse::Button::Left) {
                    draging_ = true;
                    drag_start_pos_ = sf::Mouse::getPosition();
                }
            }
            else if (const sf::Event::MouseButtonReleased* mouse_btn = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouse_btn->button == sf::Mouse::Button::Left) {
                    draging_ = false;
                }
            }
            else if (event->getIf<sf::Event::MouseMoved>()) {
                if (draging_) {
                    sf::Vector2i mouse_pos = sf::Mouse::getPosition();
                    sf::Vector2i delta = drag_start_pos_ - mouse_pos;
                    drag_start_pos_ = mouse_pos;

                    sf::Vector2f offset{delta.x*view_.getSize().x/window_.getSize().x, delta.y*view_.getSize().y/window_.getSize().y};

                    view_.move(offset);
                }
            }
        }
    }
    void Update(float delta_time) {
        static float timer = 0.;
        timer += delta_time;
        if (timer >= 0.1) {
            timer = 0.;
            GameOfLife(grid_);
        }
    }

    void Render(void) {
        window_.clear(sf::Color::Black);
        window_.setView(view_);

        sf::RectangleShape cell_rect{sf::Vector2f{cell_size_, cell_size_}};
        cell_rect.setFillColor(sf::Color::Red);

        const int rows = static_cast<int>(grid_.size());
        const int cols = rows ? static_cast<int>(grid_[0].size()) : 0;

        const auto center = view_.getCenter();
        const auto size   = view_.getSize();
        const float left   = center.x - size.x * 0.5f;
        const float top    = center.y - size.y * 0.5f;
        const float right  = center.x + size.x * 0.5f;
        const float bottom = center.y + size.y * 0.5f;

        // 用 floor/ceil 更稳妥地覆盖边界
        const int startCol = std::max(0, static_cast<int>(std::floor(left   / cell_size_)));
        const int endCol   = std::min(cols, static_cast<int>(std::ceil( right / cell_size_)));
        const int startRow = std::max(0, static_cast<int>(std::floor(top    / cell_size_)));
        const int endRow   = std::min(rows, static_cast<int>(std::ceil( bottom / cell_size_)));

        for (int r = startRow; r < endRow; ++r) {
            for (int c = startCol; c < endCol; ++c) {
                if (grid_[r][c]) {
                    cell_rect.setPosition(sf::Vector2f{c * cell_size_, r * cell_size_});
                    window_.draw(cell_rect);
                }
            }
        }

        window_.display();
    }

private:
    sf::RenderWindow window_;

    std::vector<std::vector<bool>> grid_;

    sf::View view_{sf::FloatRect{{0.f, 0.f}, {800.f, 600.f}}};
    float cell_size_ = 10.f;
    bool draging_ = false;
    sf::Vector2i drag_start_pos_;

    /*
    类体成员变量只能写变量名和初始化器（花括号或等号初始化）
    不能带参数的构造函数形式，除非用构造函数初始化列表
    */
    // std::vector<std::vector<bool>> grid_(80, std::vector<bool>(80, false)); 错误写法

};

int main() {
    Game{}.Run();
}
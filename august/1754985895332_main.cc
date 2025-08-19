#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window{sf::VideoMode({800, 600}), "Hello"};

    while (window.isOpen())
    {
        /* code */
        while (const std::optional event = window.pollEvent())
        {
            /* code */
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);

        window.display();
    }
    
}
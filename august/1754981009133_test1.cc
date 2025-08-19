#include <SFML/

#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 Test");

    while (window.isOpen()) {
        auto eventOpt = window.pollEvent();
        while (eventOpt) {
            sf::Event event = *eventOpt;

            // SFML 3中判断事件类型这样写：
            if (event.is<sf::Event::Closed>()) {
                window.close();
            }

            eventOpt = window.pollEvent();
        }

        window.clear(sf::Color::Black);
        window.display();
    }

    return 0;
}

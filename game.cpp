
#include<SFML/Graphics.hpp>

int main() {

    // building our jet and window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Fighter Jet");
    window.setFramerateLimit(60);           // 60 frame limit ensures the game runs at a smooth and predictable speed on any computer, otherwise the game might crash on low-processing pcs

    sf::RectangleShape jet(sf::Vector2f(60.f, 30.f));
    jet.setFillColor(sf::Color::Cyan);
    jet.setPosition({100.f, 285.f});

    float jetSpeed = 6.f;

    bool movingUp = false, movingDown = false;    //movement flags, they will turn true if keys are pressed

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) 
                window.close();

            // adding functionality to jet to move up and down
        
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {

                // when the desired up-down keys are pressed they will turn the two flags true
                if (keyPressed->code == sf::Keyboard::Key::Up) movingUp = true;
                if (keyPressed->code == sf::Keyboard::Key::Down) movingDown = true;
            
            }

            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {

                // when the desired up-down keys are released from pressed state, the two flags will turn flase again
                if (keyReleased->code == sf::Keyboard::Key::Up) movingUp = false;
                if (keyReleased->code == sf::Keyboard::Key::Down) movingDown = false;
            
            }
            // Salamn
        }

        // the actual up-down movement depending the current state of two flags: if true (when keys are pressed), the up/down movement takes place. if false (when keys are released), the movement is finished

        if (movingUp)
            jet.move({0.f, -jetSpeed});
        if (movingDown)
            jet.move({0.f, jetSpeed});

        /*
        x-coordinate here is zero, but we don't want horizontal(left-right) movement, we put jetSpeed and -jetSpeed for up-down movement in y-axis
        */
        
        window.clear(sf::Color(15,15,30));

        window.draw(jet);

        window.display();

    }

    return 0;
}
#include <SFML/Graphics.hpp>
#include <vector>

#include "bullet.h"
#include "spaceship.h"

constexpr unsigned int WINDOW_WIDTH = 800;
constexpr unsigned int WINDOW_HEIGHT = 600;

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Asteroid Blaster");
    window.setFramerateLimit(60);

    Spaceship spaceship(5.0f, 400.f, 500.f, WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!spaceship.run("assets/spaceship.png")) {
        return 1;
    }
    std::vector<Bullet> bullets;
    sf::Clock fireClock;
    const sf::Time fireCooldown = sf::milliseconds(250);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Handle input
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            spaceship.left();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            spaceship.right();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            spaceship.up();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            spaceship.down();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
            if (fireClock.getElapsedTime() > fireCooldown) {
                // Spawn bullet at spaceship position
                bullets.emplace_back(Bullet::createBullet(spaceship));
                fireClock.restart();
            }
        }


        for (auto& bullet : bullets) {
            bullet.update();
        }

        bullets.erase(
            std::remove_if(bullets.begin(), bullets.end(),
                           [](const Bullet& b) { return b.isOffScreen(); }),
            bullets.end()
            );

        window.clear(sf::Color::Black);
        spaceship.draw(window);
        for (const auto& bullet : bullets) {
            bullet.draw(window);
        }
        window.display();
    }

    return 0;
}

#include <iostream>

#include "spaceship.h"

Spaceship::Spaceship(float speed,
                     float xStartPos,
                     float yStartPos,
                     unsigned int moving_width,
                     unsigned int moving_height)
    : speed(speed)
{
    movingArea.width = moving_width;
    movingArea.height = moving_height;
}


bool Spaceship::run(const std::string &path)
{
    if (!spaceshipTexture.loadFromFile(path)) {
        std::cerr << "Failed to load spaceship texture!\n";
        return false;
    }
    spaceship.setTexture(spaceshipTexture);
    spaceship.setScale(0.2f, 0.2f); // Resize if it's too big
    spaceship.setPosition(400.f, 500.f); // Start near bottom
    return true;
}


void Spaceship::left()
{
    sf::FloatRect bounds = spaceship.getGlobalBounds();
    if (bounds.left - speed > 0) {
        spaceship.move(-speed, 0);
    }
}


void Spaceship::right()
{
    sf::FloatRect bounds = spaceship.getGlobalBounds();
    if (bounds.left + bounds.width + speed < movingArea.width) {
        spaceship.move(speed, 0);
    }
}


void Spaceship::up()
{
    sf::FloatRect bounds = spaceship.getGlobalBounds();
    if (bounds.top - speed > 0) {
        spaceship.move(0, -speed);
    }
}


void Spaceship::down()
{
    sf::FloatRect bounds = spaceship.getGlobalBounds();
    if (bounds.top + bounds.width + speed < movingArea.height) {
        spaceship.move(0, speed);
    }

}


void Spaceship::draw(sf::RenderWindow &window) const
{
    spaceship.getPosition();
    window.draw(spaceship);
}


sf::Vector2f Spaceship::blasterPosition() const
{
    auto pos = spaceship.getPosition();
    pos.x += spaceship.getGlobalBounds().width / 2 - 5;
    return pos;
}

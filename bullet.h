#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>
#include "spaceship.h"

class Bullet
{
public:

    void update();
    void draw(sf::RenderWindow& window) const;
    bool isOffScreen() const;

    static Bullet createBullet(const Spaceship &spaceship);

private:
    Bullet(const sf::Vector2f& position);

    sf::CircleShape shape;
    float speed = 10.f;
};

#endif // BULLET_H

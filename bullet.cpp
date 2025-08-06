#include "bullet.h"


Bullet::Bullet(const sf::Vector2f &position)
{
    shape.setRadius(5.f);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(position);
}


void Bullet::update()
{
    shape.move(0, -speed); // Move up
}


void Bullet::draw(sf::RenderWindow &window) const
{
    window.draw(shape);
}


bool Bullet::isOffScreen() const
{
    return shape.getPosition().y + shape.getRadius() < 0;
}


Bullet Bullet::createBullet(const Spaceship &spaceship)
{
    return Bullet(spaceship.blasterPosition());
}

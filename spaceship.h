#ifndef SPACESHIP_H
#define SPACESHIP_H

#include <string>
#include <SFML/Graphics.hpp>

struct SpaceshipArea
{
    unsigned int width;
    unsigned int height;
};

class Spaceship
{
public:
    Spaceship(float speed, float xStartPos, float yStartPos, unsigned int moving_width, unsigned int moving_height);

    bool run(const std::string &path);
    void left();
    void right();
    void up();
    void down();

    void draw(sf::RenderWindow &window) const;

    sf::Vector2f blasterPosition() const;
private:
    sf::Texture spaceshipTexture;
    sf::Sprite spaceship;
    SpaceshipArea movingArea;
    float speed;
};

#endif // SPACESHIP_H

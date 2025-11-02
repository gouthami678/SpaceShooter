#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.hpp>
#include <string>

class PowerUp {
public:
    PowerUp() = default;
    void setType(const std::string& t);
    const std::string& getType() const;
    void setPosition(float x, float y);
    void update();
    const sf::CircleShape& getShape() const;
    sf::FloatRect getBounds() const;

private:
    sf::CircleShape shape_;
    std::string type_;
    float speed_ = 3.f;
};

#endif // POWERUP_H

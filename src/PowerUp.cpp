#include "../include/PowerUp.hpp"

void PowerUp::setType(const std::string& t) {
    type_ = t;
    shape_.setRadius(10.f);
    shape_.setOrigin(10.f, 10.f); // center origin
    if (t == "HP") shape_.setFillColor(sf::Color::Green);
    else if (t == "Double") shape_.setFillColor(sf::Color::Cyan);
    else if (t == "Shield") shape_.setFillColor(sf::Color::Yellow);
    else if (t == "Speed") shape_.setFillColor(sf::Color::Magenta);
    else if (t == "Mega") shape_.setFillColor(sf::Color::Red);
    else shape_.setFillColor(sf::Color::White);
}

const std::string& PowerUp::getType() const {
    return type_;
}

void PowerUp::setPosition(float x, float y) {
    shape_.setPosition(x, y);
}

void PowerUp::update() {
    shape_.move(0.f, speed_);
}

const sf::CircleShape& PowerUp::getShape() const {
    return shape_;
}

sf::FloatRect PowerUp::getBounds() const {
    return shape_.getGlobalBounds();
}

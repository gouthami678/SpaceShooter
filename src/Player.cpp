#include "../include/Player.hpp"

void Player::setTexture(const sf::Texture& tex) {
    sprite_.setTexture(tex);
    sprite_.setScale(0.08f, 0.08f);
}

const sf::Sprite& Player::getSprite() const {
    return sprite_;
}

sf::Sprite& Player::sprite() {
    return sprite_;
}

void Player::setPosition(float x, float y) {
    sprite_.setPosition(x, y);
}

sf::Vector2f Player::getPosition() const {
    return sprite_.getPosition();
}

sf::FloatRect Player::getBounds() const {
    return sprite_.getGlobalBounds();
}

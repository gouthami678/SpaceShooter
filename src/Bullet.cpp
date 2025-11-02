#include "../include/Bullet.hpp"

Bullet::Bullet(const sf::Texture& tex, bool mega) : mega_(mega) {
    sprite_.setTexture(tex);
    if (mega_) {
        sprite_.setScale(0.08f, 0.08f);
    } else {
        sprite_.setScale(0.05f, 0.05f);
    }
}

void Bullet::setPosition(float x, float y) {
    sprite_.setPosition(x, y);
}

void Bullet::update() {
    sprite_.move(0, -speed_);
}

const sf::Sprite& Bullet::getSprite() const {
    return sprite_;
}

sf::FloatRect Bullet::getBounds() const {
    return sprite_.getGlobalBounds();
}

bool Bullet::isMega() const {
    return mega_;
}

#include "../include/Enemy.hpp"
#include <cmath>

void Enemy::setSprite(const sf::Texture& tex) {
    sprite_.setTexture(tex);
}

sf::Sprite& Enemy::sprite() {
    return sprite_;
}

const sf::Sprite& Enemy::getSprite() const {
    return sprite_;
}

void Enemy::setType(int t) {
    type_ = t;
}

int Enemy::getType() const {
    return type_;
}

void Enemy::setHP(int hp) {
    hp_ = hp;
}

int Enemy::getHP() const {
    return hp_;
}

void Enemy::reduceHP(int v) {
    hp_ -= v;
}

void Enemy::setSpeed(float s) {
    speed_ = s;
}

float Enemy::getSpeed() const {
    return speed_;
}

void Enemy::setDX(float dx) {
    dx_ = dx;
}

float Enemy::getDX() const {
    return dx_;
}

void Enemy::setZigzagPhase(float p) {
    zigzagPhase_ = p;
}

float Enemy::getZigzagPhase() const {
    return zigzagPhase_;
}

void Enemy::incrementZigzagPhase(float delta) {
    zigzagPhase_ += delta;
}

void Enemy::updateMovement() {
    if (type_ == 1) {
        incrementZigzagPhase(0.08f);
        float zig = std::sin(zigzagPhase_ * 3.0f) * 2.0f;
        sprite_.move(zig + dx_ * 0.2f, speed_);
        // bounce horizontally if off-screen
        if (sprite_.getPosition().x < 0.f) {
            sprite_.setPosition(0.f, sprite_.getPosition().y);
            dx_ = 1.f;
        }
        if (sprite_.getPosition().x + sprite_.getGlobalBounds().width > 800.f) {
            sprite_.setPosition(800.f - sprite_.getGlobalBounds().width, sprite_.getPosition().y);
            dx_ = -1.f;
        }
    } else if (type_ == 2) {
        sprite_.move(0.f, speed_ * 1.4f);
    } else {
        sprite_.move(0.f, speed_);
    }
}

sf::FloatRect Enemy::getBounds() const {
    return sprite_.getGlobalBounds();
}

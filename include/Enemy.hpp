#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

class Enemy {
public:
    Enemy() = default;

    void setSprite(const sf::Texture& tex);
    sf::Sprite& sprite();
    const sf::Sprite& getSprite() const;

    void setType(int t);
    int getType() const;

    void setHP(int hp);
    int getHP() const;
    void reduceHP(int v = 1);

    void setSpeed(float s);
    float getSpeed() const;

    void setDX(float dx);
    float getDX() const;

    void setZigzagPhase(float p);
    float getZigzagPhase() const;
    void incrementZigzagPhase(float delta);

    void updateMovement();

    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite_;
    float speed_ = 2.5f;
    int hp_ = 1;
    int type_ = 0; // 0 common, 1 zigzag, 2 fast
    float dx_ = 0.f;
    float zigzagPhase_ = 0.f;
};

#endif // ENEMY_H

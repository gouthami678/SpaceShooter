#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>

class Bullet {
public:
    Bullet() = default;
    explicit Bullet(const sf::Texture& tex, bool mega = false);

    void setPosition(float x, float y);
    void update();
    const sf::Sprite& getSprite() const;
    sf::FloatRect getBounds() const;
    bool isMega() const;

private:
    sf::Sprite sprite_;
    float speed_ = 10.f;
    bool mega_ = false;
};

#endif // BULLET_H

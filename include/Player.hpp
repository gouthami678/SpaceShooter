#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

class Player {
public:
    Player() = default;
    void setTexture(const sf::Texture& tex);
    const sf::Sprite& getSprite() const;
    sf::Sprite& sprite();
    void setPosition(float x, float y);
    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite_;
};

#endif // PLAYER_H

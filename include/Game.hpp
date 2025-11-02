#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include "../include/Player.hpp"
#include "../include/Bullet.hpp"
#include "../include/Enemy.hpp"
#include "../include/PowerUp.hpp"
#include "../include/ResourceManager.hpp"

class Game {
public:
    Game();
    void run();

private:
    void loadResources();
    void resetGame();
    void handleEvents();
    void update(float dt);
    void spawnEnemiesIfNeeded();
    void moveEnemies();
    void spawnPowerUpIfNeeded();
    void movePowerUps();
    void moveBullets();
    void handleCollisions();
    void updateUI();
    void draw();

    // helpers
    void playSoundIfNotMuted(const std::string& id);
    void saveHighScore();
    void updateDifficulty();

private:
    sf::RenderWindow window_;
    Player player_;

    // bullets, enemies, powerups
    std::vector<Bullet> bullets_;
    std::vector<Enemy> enemies_;
    std::vector<PowerUp> powerUps_;

    // clocks & timers
    sf::Clock enemySpawnClock_;
    sf::Clock powerUpSpawnClock_;
    sf::Clock bulletClock_;
    sf::Clock doubleBulletClock_;
    sf::Clock shieldClock_;
    sf::Clock speedBoostClock_;
    sf::Clock megaBulletClock_;
    sf::Clock levelIntroClock_;
    sf::Clock newHighFlashClock_;

    // UI
    sf::Font font_;
    sf::Text scoreText_, hpText_, doubleTimerText_, highScoreText_;
    sf::Text gameOverText_, finalScoreText_, restartText_;
    sf::Text levelIntroText_;
    sf::Text shieldText_, speedText_, megaText_, newHighText_;

    // sounds
    sf::Sound shootSound_, hitSound_, powerSound_, loseHPSound_, gameOverSound_;

    // music
    sf::Music& bgMusic_;

    // textures for sprites
    const sf::Texture* bgTexture_ = nullptr;
    sf::Sprite background_;

    // state variables
    int score_ = 0;
    int hp_ = 5;
    int highScore_ = 0;
    bool gameOver_ = false;
    bool isMuted_ = false;

    bool doubleBulletActive_ = false;
    bool shieldActive_ = false;
    bool speedBoostActive_ = false;
    bool megaBulletActive_ = false;

    bool levelIntroActive_ = true;
    bool showNewHighFlash_ = false;

    int level_ = 1;
    float spawnInterval_ = 2.5f;
    float baseEnemySpeed_ = 2.5f;
    const float LEVEL_INTRO_DURATION = 2.0f;
    const float NEW_HIGH_FLASH_DURATION = 2.5f;
};

#endif // GAME_H

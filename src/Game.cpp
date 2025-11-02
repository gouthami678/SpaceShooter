#include "../include/Game.hpp"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>


Game::Game()
: window_(sf::VideoMode(800, 600), "Space Shooter"),
  bgMusic_(ResourceManager::instance().getMusic())
{
    window_.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    loadResources();

    // background
    bgTexture_ = &ResourceManager::instance().getTexture("background");
    background_.setTexture(*bgTexture_);
    background_.setScale(800.f / bgTexture_->getSize().x, 600.f / bgTexture_->getSize().y);

    // player
    player_.setTexture(ResourceManager::instance().getTexture("player"));
    player_.setPosition(400.f, 500.f);

    // prepare sounds with persistent buffers
    shootSound_.setBuffer(ResourceManager::instance().getSoundBuffer("shoot"));
    hitSound_.setBuffer(ResourceManager::instance().getSoundBuffer("hit"));
    powerSound_.setBuffer(ResourceManager::instance().getSoundBuffer("pickup"));
    loseHPSound_.setBuffer(ResourceManager::instance().getSoundBuffer("hploss"));
    gameOverSound_.setBuffer(ResourceManager::instance().getSoundBuffer("gameover"));

    // fonts & texts
    font_ = ResourceManager::instance().getFont("mainfont");
    scoreText_.setFont(font_);
    hpText_.setFont(font_);
    doubleTimerText_.setFont(font_);
    highScoreText_.setFont(font_);
    gameOverText_.setFont(font_);
    finalScoreText_.setFont(font_);
    restartText_.setFont(font_);
    levelIntroText_.setFont(font_);
    shieldText_.setFont(font_);
    speedText_.setFont(font_);
    megaText_.setFont(font_);
    newHighText_.setFont(font_);

    scoreText_.setCharacterSize(20);
    hpText_.setCharacterSize(20);
    doubleTimerText_.setCharacterSize(18);
    highScoreText_.setCharacterSize(20);
    levelIntroText_.setCharacterSize(40);
    shieldText_.setCharacterSize(18);
    speedText_.setCharacterSize(18);
    megaText_.setCharacterSize(18);
    newHighText_.setCharacterSize(30);

    scoreText_.setPosition(10.f, 10.f);
    hpText_.setPosition(10.f, 40.f);
    doubleTimerText_.setPosition(10.f, 70.f);
    highScoreText_.setPosition(650.f, 10.f);
    shieldText_.setPosition(10.f, 100.f);
    speedText_.setPosition(10.f, 130.f);
    megaText_.setPosition(10.f, 160.f);

    gameOverText_.setCharacterSize(40);
    gameOverText_.setFillColor(sf::Color::Red);
    gameOverText_.setPosition(230.f, 220.f);
    gameOverText_.setString("GAME OVER");

    finalScoreText_.setCharacterSize(25);
    finalScoreText_.setFillColor(sf::Color::White);
    finalScoreText_.setPosition(280.f, 280.f);

    restartText_.setCharacterSize(22);
    restartText_.setFillColor(sf::Color::Yellow);
    restartText_.setPosition(260.f, 330.f);
    restartText_.setString("Press R to Restart");

    levelIntroText_.setFillColor(sf::Color::White);
    levelIntroText_.setPosition(300.f, 250.f);

    newHighText_.setFillColor(sf::Color::Yellow);
    newHighText_.setPosition(260.f, 350.f);
    newHighText_.setString("NEW HIGH SCORE!");

    // read highscore
    std::ifstream infile("highscore.txt");
    if (infile.is_open()) infile >> highScore_;
    infile.close();

    // music
    bgMusic_.setLoop(true);
    bgMusic_.play();

    // set initial level intro
    level_ = 1;
    levelIntroActive_ = true;
    levelIntroText_.setString("LEVEL 1");
    levelIntroClock_.restart();
    updateDifficulty();
}

void Game::loadResources() {
    ResourceManager& rm = ResourceManager::instance();
    // textures
    rm.loadTexture("background", "../assets/background.png");
    rm.loadTexture("player", "../assets/player.png");
    rm.loadTexture("bullet", "../assets/bullet.png");
    rm.loadTexture("enemy1", "../assets/enemy1.png");
    rm.loadTexture("enemy2", "../assets/enemy2.png");
    rm.loadTexture("enemy3", "../assets/enemy3.png");

    // sounds
    rm.loadSoundBuffer("shoot", "../assets/shoot.ogg");
    rm.loadSoundBuffer("hit", "../assets/enemy_hit.wav");
    rm.loadSoundBuffer("pickup", "../assets/pickup.wav");
    rm.loadSoundBuffer("hploss", "../assets/hp_loss.wav");
    rm.loadSoundBuffer("gameover", "../assets/gameover.wav");

    // font
    rm.loadFont("mainfont", "../assets/font.ttf");

    // music
    rm.openMusic("../assets/music.wav");
}

void Game::run() {
    while (window_.isOpen()) {
        handleEvents();

        // level intro handling
        if (levelIntroActive_) {
            if (levelIntroClock_.getElapsedTime().asSeconds() >= LEVEL_INTRO_DURATION) {
                levelIntroActive_ = false;
                enemySpawnClock_.restart();
            }
        }

        if (!gameOver_ && !levelIntroActive_) {
            float dt = 1.f / 60.f; // we limit framerate; dt not used heavily
            update(dt);
        }

        updateUI();
        draw();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::M) {
            isMuted_ = !isMuted_;
            if (isMuted_) {
                bgMusic_.pause();
                shootSound_.setVolume(0);
                hitSound_.setVolume(0);
                powerSound_.setVolume(0);
                loseHPSound_.setVolume(0);
                gameOverSound_.setVolume(0);
            } else {
                bgMusic_.play();
                shootSound_.setVolume(100);
                hitSound_.setVolume(100);
                powerSound_.setVolume(100);
                loseHPSound_.setVolume(100);
                gameOverSound_.setVolume(100);
            }
        }

        if (gameOver_ && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
            resetGame();
        }
    }
}

void Game::update(float dt) {
    // handle input movement and shooting
    float playerSpeed = speedBoostActive_ ? 8.f : 5.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && player_.getBounds().left > 0.f)
        player_.sprite().move(-playerSpeed, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)
        && player_.getBounds().left + player_.getBounds().width < 800.f)
        player_.sprite().move(playerSpeed, 0.f);

    // shooting
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && bulletClock_.getElapsedTime().asMilliseconds() > 250) {
        const sf::Texture& btex = ResourceManager::instance().getTexture("bullet");
        if (megaBulletActive_) {
            Bullet nb(btex, true);
            nb.setPosition(player_.getPosition().x + player_.getBounds().width / 2.f - 10.f, player_.getPosition().y);
            bullets_.push_back(nb);
            if (doubleBulletActive_) {
                Bullet eb(btex, true);
                eb.setPosition(player_.getPosition().x + player_.getBounds().width / 2.f + 20.f, player_.getPosition().y);
                bullets_.push_back(eb);
            }
        } else {
            Bullet nb(btex, false);
            nb.setPosition(player_.getPosition().x + player_.getBounds().width / 2.f - 5.f, player_.getPosition().y);
            bullets_.push_back(nb);
            if (doubleBulletActive_) {
                Bullet eb(btex, false);
                eb.setPosition(player_.getPosition().x + player_.getBounds().width / 2.f + 15.f, player_.getPosition().y);
                bullets_.push_back(eb);
            }
        }
        playSoundIfNotMuted("shoot");
        bulletClock_.restart();
    }

    // move bullets
    moveBullets();

    // spawn enemies
    spawnEnemiesIfNeeded();

    // move enemies
    moveEnemies();

    // spawn powerups
    spawnPowerUpIfNeeded();

    // move powerups
    movePowerUps();

    // handle collisions (bullets<->enemies, player<->powerups, player<->enemies)
    handleCollisions();

    // timers for powerups
    if (doubleBulletActive_) {
        int remaining = 10 - static_cast<int>(doubleBulletClock_.getElapsedTime().asSeconds());
        if (remaining <= 0) doubleBulletActive_ = false;
    }

    if (shieldActive_) {
        int remaining = 8 - static_cast<int>(shieldClock_.getElapsedTime().asSeconds());
        if (remaining <= 0) shieldActive_ = false;
    }

    if (speedBoostActive_) {
        int remaining = 6 - static_cast<int>(speedBoostClock_.getElapsedTime().asSeconds());
        if (remaining <= 0) speedBoostActive_ = false;
    }

    if (megaBulletActive_) {
        int remaining = 8 - static_cast<int>(megaBulletClock_.getElapsedTime().asSeconds());
        if (remaining <= 0) megaBulletActive_ = false;
    }

    // check enemies reaching bottom handled in moveEnemies (hp decreased there)

    // check player <-> enemy collisions (respect shield)
    for (size_t i = 0; i < enemies_.size();) {
        if (player_.getBounds().intersects(enemies_[i].getBounds())) {
            enemies_.erase(enemies_.begin() + i);
            if (!shieldActive_) {
                hp_--;
                playSoundIfNotMuted("hploss");
            } else {
                playSoundIfNotMuted("hit");
            }
        } else ++i;
    }

    // game over check
    if (hp_ <= 0 && !gameOver_) {
        gameOver_ = true;
        playSoundIfNotMuted("gameover");
        bgMusic_.stop();
        finalScoreText_.setString("Final Score: " + std::to_string(score_));
        saveHighScore();

        if (score_ > 0 && score_ == highScore_) {
            showNewHighFlash_ = true;
            newHighFlashClock_.restart();
        }
    }

    // level progression
    int levelTarget = level_ * 100;
    if (score_ >= levelTarget) {
        level_++;
        updateDifficulty();
        levelIntroActive_ = true;
        levelIntroText_.setString("LEVEL " + std::to_string(level_));
        levelIntroClock_.restart();
    }
}

void Game::spawnEnemiesIfNeeded() {
    if (enemySpawnClock_.getElapsedTime().asSeconds() > spawnInterval_) {
        Enemy e;
        int r = std::rand() % 100;
        if (r < 70) {
            e.setType(0);
            e.setHP(1);
            e.setSpeed(baseEnemySpeed_ + (std::rand() % 100) / 100.0f);
            e.setSprite(ResourceManager::instance().getTexture("enemy1"));
            e.sprite().setScale(0.1f, 0.1f);
        } else if (r < 95) {
            e.setType(1);
            e.setHP(2);
            e.setSpeed(baseEnemySpeed_ - 0.3f + (std::rand() % 100) / 100.0f);
            e.setSprite(ResourceManager::instance().getTexture("enemy2"));
            e.sprite().setScale(0.11f, 0.11f);
            e.setDX((std::rand() % 2 == 0) ? 1.f : -1.f);
            e.setZigzagPhase((std::rand() % 100) / 100.0f);
        } else {
            if (level_ >= 3) {
                e.setType(2);
                e.setHP(1);
                e.setSpeed(baseEnemySpeed_ + 1.0f + (std::rand() % 100) / 100.0f);
                e.setSprite(ResourceManager::instance().getTexture("enemy3"));
                e.sprite().setScale(0.08f, 0.08f);
            } else {
                e.setType(0);
                e.setHP(1);
                e.setSpeed(baseEnemySpeed_ + (std::rand() % 100) / 100.0f);
                e.setSprite(ResourceManager::instance().getTexture("enemy1"));
                e.sprite().setScale(0.1f, 0.1f);
            }
        }
        float px = static_cast<float>(std::rand() % 760);
        e.sprite().setPosition(px, -50.f);
        enemies_.push_back(e);
        enemySpawnClock_.restart();
    }
}

void Game::moveEnemies() {
    for (size_t i = 0; i < enemies_.size();) {
        enemies_[i].updateMovement();
        if (enemies_[i].getBounds().top > 600.f) {
            enemies_.erase(enemies_.begin() + i);
            hp_--;
            playSoundIfNotMuted("hploss");
        } else ++i;
    }
}

void Game::spawnPowerUpIfNeeded() {
    if (powerUpSpawnClock_.getElapsedTime().asSeconds() > 6.f) {
        PowerUp p;
        int r = std::rand() % 5;
        if (r == 0) p.setType("HP");
        else if (r == 1) p.setType("Double");
        else if (r == 2) p.setType("Shield");
        else if (r == 3) p.setType("Speed");
        else p.setType("Mega");
        float px = static_cast<float>(std::rand() % 780);
        p.setPosition(px, -20.f);
        powerUps_.push_back(p);
        powerUpSpawnClock_.restart();
    }
}

void Game::movePowerUps() {
    for (size_t i = 0; i < powerUps_.size();) {
        powerUps_[i].update();
        if (powerUps_[i].getBounds().top > 600.f) {
            powerUps_.erase(powerUps_.begin() + i);
        } else ++i;
    }
}

void Game::moveBullets() {
    for (size_t i = 0; i < bullets_.size();) {
        bullets_[i].update();
        if (bullets_[i].getBounds().top < -20.f) {
            bullets_.erase(bullets_.begin() + i);
        } else ++i;
    }
}

void Game::handleCollisions() {
    // Bullet vs Enemy
    for (size_t i = 0; i < enemies_.size();) {
        bool enemyKilled = false;
        for (size_t j = 0; j < bullets_.size();) {
            if (enemies_[i].getBounds().intersects(bullets_[j].getBounds())) {
                if (megaBulletActive_) {
                    playSoundIfNotMuted("hit");
                    enemies_.erase(enemies_.begin() + i);
                    bullets_.erase(bullets_.begin() + j);
                    score_ += 10;
                    if (score_ > highScore_) highScore_ = score_;
                    enemyKilled = true;
                } else {
                    enemies_[i].reduceHP(1);
                    bullets_.erase(bullets_.begin() + j);
                    if (enemies_[i].getHP() <= 0) {
                        playSoundIfNotMuted("hit");
                        enemies_.erase(enemies_.begin() + i);
                        score_ += 10;
                        if (score_ > highScore_) highScore_ = score_;
                        enemyKilled = true;
                    } else {
                        playSoundIfNotMuted("hit");
                    }
                }
                break; // break bullets loop after modification
            } else ++j;
        }
        if (!enemyKilled) ++i;
    }

    // Player vs PowerUp
    for (size_t i = 0; i < powerUps_.size();) {
        if (powerUps_[i].getBounds().intersects(player_.getBounds())) {
            std::string t = powerUps_[i].getType();
            if (t == "HP") {
                if (hp_ < 5) hp_ += 1;
            } else if (t == "Double") {
                doubleBulletActive_ = true;
                doubleBulletClock_.restart();
            } else if (t == "Shield") {
                shieldActive_ = true;
                shieldClock_.restart();
            } else if (t == "Speed") {
                speedBoostActive_ = true;
                speedBoostClock_.restart();
            } else if (t == "Mega") {
                megaBulletActive_ = true;
                megaBulletClock_.restart();
            }
            playSoundIfNotMuted("pickup");
            powerUps_.erase(powerUps_.begin() + i);
        } else ++i;
    }
}

void Game::updateUI() {
    scoreText_.setString("Score: " + std::to_string(score_));
    hpText_.setString("HP: " + std::to_string(hp_));
    highScoreText_.setString("High: " + std::to_string(highScore_));

    if (doubleBulletActive_) {
        int remaining = 10 - static_cast<int>(doubleBulletClock_.getElapsedTime().asSeconds());
        if (remaining > 0) doubleTimerText_.setString("Double Bullets: " + std::to_string(remaining) + "s");
        else doubleTimerText_.setString("");
    } else doubleTimerText_.setString("");

    if (shieldActive_) {
        int remaining = 8 - static_cast<int>(shieldClock_.getElapsedTime().asSeconds());
        if (remaining > 0) shieldText_.setString("Shield: " + std::to_string(remaining) + "s");
        else shieldText_.setString("");
    }

    if (speedBoostActive_) {
        int remaining = 6 - static_cast<int>(speedBoostClock_.getElapsedTime().asSeconds());
        if (remaining > 0) speedText_.setString("Speed: " + std::to_string(remaining) + "s");
        else speedText_.setString("");
    }

    if (megaBulletActive_) {
        int remaining = 8 - static_cast<int>(megaBulletClock_.getElapsedTime().asSeconds());
        if (remaining > 0) megaText_.setString("Mega: " + std::to_string(remaining) + "s");
        else megaText_.setString("");
    }
}

void Game::draw() {
    window_.clear();
    window_.draw(background_);

    if (levelIntroActive_) {
        window_.draw(levelIntroText_);
    } else {
        window_.draw(player_.getSprite());
        for (auto& b : bullets_) window_.draw(b.getSprite());
        for (auto& e : enemies_) window_.draw(e.getSprite());
        for (auto& p : powerUps_) window_.draw(p.getShape());

        window_.draw(scoreText_);
        window_.draw(hpText_);
        window_.draw(highScoreText_);
        if (doubleBulletActive_) window_.draw(doubleTimerText_);
        if (shieldActive_) window_.draw(shieldText_);
        if (speedBoostActive_) window_.draw(speedText_);
        if (megaBulletActive_) window_.draw(megaText_);
    }

    if (gameOver_) {
        window_.draw(gameOverText_);
        window_.draw(finalScoreText_);
        window_.draw(restartText_);

        if (showNewHighFlash_) {
            float elapsed = newHighFlashClock_.getElapsedTime().asSeconds();
            if (elapsed < NEW_HIGH_FLASH_DURATION) {
                int flashesPerSec = 6;
                if ((static_cast<int>(elapsed * flashesPerSec) % 2) == 0) {
                    window_.draw(newHighText_);
                }
            } else {
                showNewHighFlash_ = false;
            }
        }
    }

    window_.display();
}

void Game::playSoundIfNotMuted(const std::string& id) {
    if (isMuted_) return;

    if (id == "shoot") {
        shootSound_.play();
    } else if (id == "hit") {
        hitSound_.play();
    } else if (id == "pickup") {
        powerSound_.play();
    } else if (id == "hploss") {
        loseHPSound_.play();
    } else if (id == "gameover") {
        gameOverSound_.play();
    }
}

void Game::saveHighScore() {
    std::ofstream outfile("highscore.txt");
    if (outfile.is_open()) {
        outfile << highScore_;
        outfile.close();
    } else {
        std::cerr << "Couldn't write highscore.txt\n";
    }
}

void Game::resetGame() {
    gameOver_ = false;
    score_ = 0;
    hp_ = 5;
    enemies_.clear();
    bullets_.clear();
    powerUps_.clear();
    doubleBulletActive_ = false;
    shieldActive_ = false;
    speedBoostActive_ = false;
    megaBulletActive_ = false;
    doubleTimerText_.setString("");
    bgMusic_.play();
    level_ = 1;
    updateDifficulty();
    levelIntroActive_ = true;
    levelIntroText_.setString("LEVEL 1");
    levelIntroClock_.restart();
}

void Game::updateDifficulty() {
    spawnInterval_ = std::max(0.35f, 1.0f - (level_ - 1) * 0.08f);
    baseEnemySpeed_ = 2.2f + (level_ - 1) * 0.4f;
}

#include "../include/ResourceManager.hpp"
#include <iostream>

ResourceManager& ResourceManager::instance() {
    static ResourceManager rw;
    return rw;
}

bool ResourceManager::loadTexture(const std::string& id, const std::string& filename) {
    sf::Texture tex;
    if (!tex.loadFromFile(filename)) {
        std::cerr << "Failed to load texture: " << filename << '\n';
        return false;
    }
    textures_.emplace(id, std::move(tex));
    return true;
}

sf::Texture& ResourceManager::getTexture(const std::string& id) {
    return textures_.at(id);
}

bool ResourceManager::loadSoundBuffer(const std::string& id, const std::string& filename) {
    sf::SoundBuffer buf;
    if (!buf.loadFromFile(filename)) {
        std::cerr << "Failed to load sound: " << filename << '\n';
        return false;
    }
    soundBuffers_.emplace(id, std::move(buf));
    return true;
}

sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& id) {
    return soundBuffers_.at(id);
}

bool ResourceManager::loadFont(const std::string& id, const std::string& filename) {
    sf::Font f;
    if (!f.loadFromFile(filename)) {
        std::cerr << "Failed to load font: " << filename << '\n';
        return false;
    }
    fonts_.emplace(id, std::move(f));
    return true;
}

sf::Font& ResourceManager::getFont(const std::string& id) {
    return fonts_.at(id);
}

bool ResourceManager::openMusic(const std::string& filename) {
    if (!music_.openFromFile(filename)) {
        std::cerr << "Failed to open music: " << filename << '\n';
        return false;
    }
    return true;
}

sf::Music& ResourceManager::getMusic() {
    return music_;
}

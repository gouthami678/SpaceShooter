#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <unordered_map>

class ResourceManager {
public:
    static ResourceManager& instance();

    // Textures
    bool loadTexture(const std::string& id, const std::string& filename);
    sf::Texture& getTexture(const std::string& id);

    // Sound buffers
    bool loadSoundBuffer(const std::string& id, const std::string& filename);
    sf::SoundBuffer& getSoundBuffer(const std::string& id);

    // Font
    bool loadFont(const std::string& id, const std::string& filename);
    sf::Font& getFont(const std::string& id);

    // Music (streaming)
    bool openMusic(const std::string& filename);
    sf::Music& getMusic();

private:
    ResourceManager() = default;
    ~ResourceManager() = default;

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    std::unordered_map<std::string, sf::Texture> textures_;
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers_;
    std::unordered_map<std::string, sf::Font> fonts_;
    sf::Music music_;
};

#endif // RESOURCE_MANAGER_H

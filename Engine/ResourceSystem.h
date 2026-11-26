#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace XYZEngine
{
class ResourceSystem
{
  public:
    static ResourceSystem *Instance();

    void LoadTexture(const std::string &name, std::string sourcePath, bool isSmooth = true);
    const sf::Texture *GetTextureShared(const std::string &name) const;
    std::unique_ptr<sf::Texture> GetTextureCopy(const std::string &name) const;
    void DeleteSharedTexture(const std::string &name);

    void LoadTextureMap(const std::string &name, std::string sourcePath, sf::Vector2u elementPixelSize, int totalElements, bool isSmooth = true);
    const sf::Texture *GetTextureMapElementShared(const std::string &name, int elementIndex) const;
    std::unique_ptr<sf::Texture> GetTextureMapElementCopy(const std::string &name, int elementIndex) const;
    int GetTextureMapElementsCount(const std::string &name) const;
    void DeleteSharedTextureMap(const std::string &name);

    // Add Music
    void LoadSound(const std::string &name, std::string sourcePath);
    const sf::SoundBuffer *GetSound(const std::string &name) const;
    void DeleteSound(const std::string &name);

    void Clear();

  private:
    std::map<std::string, std::unique_ptr<sf::Texture>> textures;
    std::map<std::string, std::vector<std::unique_ptr<sf::Texture>>> textureMaps;
    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> sounds;

    ResourceSystem() = default;
    ~ResourceSystem() = default;

    ResourceSystem(ResourceSystem const &) = delete;
    ResourceSystem &operator=(ResourceSystem const &) = delete;
};
} // namespace XYZEngine

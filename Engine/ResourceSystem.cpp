#include "pch.h"
#include "ResourceSystem.h"
#include "Logger.h"
#include <utility>

namespace XYZEngine
{
ResourceSystem *ResourceSystem::Instance()
{
    static ResourceSystem resourceSystem;
    return &resourceSystem;
}

void ResourceSystem::LoadTexture(const std::string &name, std::string sourcePath, bool isSmooth)
{
    if (textures.find(name) != textures.end())
    {
        return;
    }

    auto newTexture = std::make_unique<sf::Texture>();
    if (newTexture->loadFromFile(sourcePath))
    {
        newTexture->setSmooth(isSmooth);
        textures.emplace(name, std::move(newTexture));
    }
    else
    {
        LOG_ERROR("Not loaded texture " + name);
    }
}
const sf::Texture *ResourceSystem::GetTextureShared(const std::string &name) const
{
    const auto texture = textures.find(name);
    return texture != textures.end() ? texture->second.get() : nullptr;
}
std::unique_ptr<sf::Texture> ResourceSystem::GetTextureCopy(const std::string &name) const
{
    const auto *texture = GetTextureShared(name);
    return texture ? std::make_unique<sf::Texture>(*texture) : nullptr;
}
void ResourceSystem::DeleteSharedTexture(const std::string &name)
{
    textures.erase(name);
}

void ResourceSystem::LoadTextureMap(const std::string &name, std::string sourcePath, sf::Vector2u elementPixelSize, int totalElements, bool isSmooth)
{
    if (textureMaps.find(name) != textureMaps.end())
    {
        return;
    }

    sf::Texture textureMap;
    if (textureMap.loadFromFile(sourcePath))
    {
        std::vector<std::unique_ptr<sf::Texture>> textureMapElements;

        auto textureSize = textureMap.getSize();
        int loadedElements = 0;

        for (unsigned int y = 0; y + elementPixelSize.y <= textureSize.y; y += elementPixelSize.y)
        {
            if (loadedElements == totalElements)
            {
                break;
            }

            for (unsigned int x = 0; x + elementPixelSize.x <= textureSize.x; x += elementPixelSize.x)
            {
                if (loadedElements == totalElements)
                {
                    break;
                }

                auto newTextureMapElement = std::make_unique<sf::Texture>();
                if (newTextureMapElement->loadFromFile(sourcePath, sf::IntRect(x, y, elementPixelSize.x, elementPixelSize.y)))
                {
                    newTextureMapElement->setSmooth(isSmooth);
                    textureMapElements.push_back(std::move(newTextureMapElement));
                }
                loadedElements++;
            }
        }

        textureMaps.emplace(name, std::move(textureMapElements));
    }
    else
    {
        LOG_ERROR("Not loaded texture map " + name);
    }
}
const sf::Texture *ResourceSystem::GetTextureMapElementShared(const std::string &name, int elementIndex) const
{
    auto textureMap = textureMaps.find(name);
    if (textureMap == textureMaps.end())
        return nullptr;
    const auto &elements = textureMap->second;
    if (elementIndex < 0 || static_cast<std::size_t>(elementIndex) >= elements.size())
        return nullptr;
    return elements[elementIndex].get();
}
std::unique_ptr<sf::Texture> ResourceSystem::GetTextureMapElementCopy(const std::string &name, int elementIndex) const
{
    const auto *texture = GetTextureMapElementShared(name, elementIndex);
    return texture ? std::make_unique<sf::Texture>(*texture) : nullptr;
}
int ResourceSystem::GetTextureMapElementsCount(const std::string &name) const
{
    const auto textureMap = textureMaps.find(name);
    return textureMap != textureMaps.end() ? static_cast<int>(textureMap->second.size()) : 0;
}
void ResourceSystem::DeleteSharedTextureMap(const std::string &name)
{
    textureMaps.erase(name);
}

// Add Music
void ResourceSystem::LoadSound(const std::string &name, std::string sourcePath)
{
    if (sounds.find(name) != sounds.end())
    {
        return;
    }

    auto newSoundBuffer = std::make_unique<sf::SoundBuffer>();
    if (newSoundBuffer->loadFromFile(sourcePath))
    {
        sounds.emplace(name, std::move(newSoundBuffer));
    }
    else
    {
        LOG_ERROR("Not loaded sound " + name);
    }
}

const sf::SoundBuffer *ResourceSystem::GetSound(const std::string &name) const
{
    const auto sound = sounds.find(name);
    return sound != sounds.end() ? sound->second.get() : nullptr;
}

void ResourceSystem::DeleteSound(const std::string &name)
{
    sounds.erase(name);
}

void ResourceSystem::Clear()
{
    sounds.clear();
    textureMaps.clear();
    textures.clear();
}
} // namespace XYZEngine

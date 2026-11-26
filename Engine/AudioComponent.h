#pragma once

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <memory>
#include "Component.h"

namespace XYZEngine
{
class AudioComponent : public Component
{
  public:
    AudioComponent(GameObject *gameObject);
    ~AudioComponent() override;

    // from class Component
    void Update(float deltaTime) override;
    void Render() override;

    // Setters
    void SetAudio(const sf::SoundBuffer &audio);
    void SetLoop(bool loop);

    void SetVolume(float volume);
    void Play();
    void Stop();
    void Pause();
    void Resume();

  private:
    std::unique_ptr<sf::Sound> sound;
};

} // namespace XYZEngine
#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>
#include "TransformComponent.h"

namespace XYZEngine
{
class CameraComponent : public Component
{
  public:
    CameraComponent(GameObject *gameObject);
    ~CameraComponent() override = default;

    void Update(float deltaTime) override;
    void Render() override;

    void SetWindow(sf::RenderWindow *newWindow);
    void ZoomBy(float newZoom);

    void SetBaseResolution(int width, int height);

  private:
    TransformComponent *transform;
    sf::RenderWindow *window;
    std::unique_ptr<sf::View> view;
};
} // namespace XYZEngine
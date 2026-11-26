#include "pch.h"
#include "SpriteColliderComponent.h"
#include <stdexcept>

namespace XYZEngine
{
SpriteColliderComponent::SpriteColliderComponent(GameObject *gameObject) : ColliderComponent(gameObject), sprite(nullptr)
{
    auto spriteRenderer = gameObject->GetComponent<SpriteRendererComponent>();
    if (spriteRenderer == nullptr)
    {
        throw std::logic_error("SpriteColliderComponent requires a SpriteRendererComponent.");
    }

    sprite = spriteRenderer->GetSprite();

    auto spriteBounds = sprite->getGlobalBounds();
    float boundsWidth = spriteBounds.width;
    float boundsHeight = spriteBounds.height;
    if (useCustomSize)
    {
        boundsWidth = customWidth;
        boundsHeight = customHeight;
    }

    auto position = gameObject->GetComponent<TransformComponent>()->GetWorldPosition();
    bounds = {position.x - 0.5f * boundsWidth,
              position.y - 0.5f * boundsHeight,
              boundsWidth,
              boundsHeight};

    PhysicsSystem::Instance()->Subscribe(this);
}
SpriteColliderComponent::~SpriteColliderComponent()
{
    PhysicsSystem::Instance()->Unsubscribe(this);
}

void SpriteColliderComponent::Update(float deltaTime)
{
    // Bounds must come from the transform: freshly created objects have not
    // been rendered yet, so the sprite position would still be (0, 0).
    auto spriteBounds = sprite->getGlobalBounds();
    float boundsWidth = spriteBounds.width;
    float boundsHeight = spriteBounds.height;
    if (useCustomSize)
    {
        boundsWidth = customWidth;
        boundsHeight = customHeight;
    }

    auto position = gameObject->GetComponent<TransformComponent>()->GetWorldPosition();
    bounds = {position.x - 0.5f * boundsWidth,
              position.y - 0.5f * boundsHeight,
              boundsWidth,
              boundsHeight};
}

void SpriteColliderComponent::SetSize(float width, float height)
{
    useCustomSize = true;
    customWidth = width;
    customHeight = height;
}
void SpriteColliderComponent::Render()
{
    sf::RectangleShape rectangle(sf::Vector2f(bounds.width, bounds.height));
    rectangle.setPosition(bounds.left, bounds.top);
    rectangle.setFillColor(sf::Color::Transparent);
    rectangle.setOutlineColor(sf::Color::White);
    rectangle.setOutlineThickness(4);

    RenderSystem::Instance()->Render(rectangle);
}
} // namespace XYZEngine
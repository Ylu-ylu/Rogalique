#pragma once

#include "GameObject.h"
#include "PhysicsSystem.h"
#include <functional>
#include <memory>

namespace XYZEngine
{
class GameWorld
{
  public:
    static GameWorld *Instance();

    void Update(float deltaTime);
    void FixedUpdate(float deltaTime);
    void Render();
    void LateUpdate();

    GameObject *CreateGameObject();
    GameObject *CreateGameObject(std::string name);
    void DestroyGameObject(GameObject *gameObject);
    void EnqueueLateAction(std::function<void()> action);
    void Clear();

    void Print() const;

  private:
    GameWorld();
    ~GameWorld() = default;

    GameWorld(GameWorld const &) = delete;
    GameWorld &operator=(GameWorld const &) = delete;

    PhysicsSystem &physics;
    float fixedCounter = 0.f;

    std::vector<GameObject *> markedToDestroyGameObjects = {};
    std::vector<std::function<void()>> lateActions = {};
    std::vector<std::unique_ptr<GameObject>> gameObjects;

    void DestroyGameObjectImmediate(GameObject *gameObject);
};
} // namespace XYZEngine

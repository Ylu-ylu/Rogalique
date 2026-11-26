#include "pch.h"
#include "GameWorld.h"

namespace XYZEngine
{
// Colliders unregister from physics as the world's objects are destroyed.
GameWorld::GameWorld() : physics(*PhysicsSystem::Instance())
{
}

// Gets the singleton instance of GameWorld
GameWorld *GameWorld::Instance()
{
    static GameWorld world;
    return &world;
}

// Updates all game objects each frame
void GameWorld::Update(float deltaTime)
{
    for (int i = 0; i < gameObjects.size(); i++)
    {
        gameObjects[i]->Update(deltaTime);
    }
}
// Updates the physics system with a fixed time step
// Accumulates time and performs physics update when fixed time is reached
void GameWorld::FixedUpdate(float deltaTime)
{
    fixedCounter += deltaTime;
    const float fixedStep = physics.GetFixedDeltaTime();
    while (fixedCounter >= fixedStep)
    {
        fixedCounter -= fixedStep;
        physics.Update();
    }
}
// Renders all game objects to the screen
// Called once per frame to visualize all objects
void GameWorld::Render()
{
    for (int i = 0; i < gameObjects.size(); i++)
    {
        gameObjects[i]->Render();
    }
}
// Performs deferred operations after all frame updates
// Runs queued actions first, then removes objects marked for destruction
void GameWorld::LateUpdate()
{
    while (!lateActions.empty())
    {
        auto action = lateActions.front();
        lateActions.erase(lateActions.begin());
        action();
    }

    while (!markedToDestroyGameObjects.empty())
    {
        DestroyGameObjectImmediate(markedToDestroyGameObjects.back());
    }
}

// Defers an action to the end of the frame, after physics and rendering finished.
// Level transitions must use this: rebuilding the world inside a physics
// callback would mutate colliders while PhysicsSystem iterates them.
void GameWorld::EnqueueLateAction(std::function<void()> action)
{
    lateActions.push_back(action);
}

// Creates a new game object without a name and adds it to the world
// Returns a pointer to the created object
GameObject *GameWorld::CreateGameObject()
{
    auto newGameObject = std::make_unique<GameObject>();
    GameObject *gameObject = newGameObject.get();
    gameObjects.push_back(std::move(newGameObject));
    return gameObject;
}
// Creates a new game object with the specified name and adds it to the world
// Returns a pointer to the created object
GameObject *GameWorld::CreateGameObject(std::string name)
{
    auto newGameObject = std::make_unique<GameObject>(std::move(name));
    GameObject *gameObject = newGameObject.get();
    gameObjects.push_back(std::move(newGameObject));
    return gameObject;
}
// Marks a game object for destruction (will be removed in LateUpdate)
// This is a safe deletion method since it doesn't break iterators during loops
void GameWorld::DestroyGameObject(GameObject *gameObject)
{
    markedToDestroyGameObjects.push_back(gameObject);
}
// The world owns both root objects and their children.
void GameWorld::Clear()
{
    markedToDestroyGameObjects.clear();
    gameObjects.clear();
    fixedCounter = 0.f;
}

// Prints the hierarchy of all objects in the world to console for debugging
// Only root objects (those without a parent) and their hierarchy are printed
void GameWorld::Print() const
{
    for (auto &obj : gameObjects)
    {
        if (obj == nullptr)
        {
            continue;
        }
        if (obj->GetComponent<TransformComponent>()->GetParent() == nullptr)
        {
            obj->Print();
        }
    }
}

// Remove descendants before their parent, disposing of duplicate pending removals.
void GameWorld::DestroyGameObjectImmediate(GameObject *gameObject)
{
    while (!gameObject->children.empty())
    {
        DestroyGameObjectImmediate(gameObject->children.back());
    }

    auto parent = gameObject->GetComponent<TransformComponent>()->GetParent();
    if (parent != nullptr)
    {
        parent->GetGameObject()->RemoveChild(gameObject);
    }

    markedToDestroyGameObjects.erase(std::remove(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(), gameObject),
                                     markedToDestroyGameObjects.end());
    gameObjects.erase(std::remove_if(gameObjects.begin(), gameObjects.end(),
                                     [gameObject](const auto &owned) { return owned.get() == gameObject; }),
                      gameObjects.end());
}
} // namespace XYZEngine

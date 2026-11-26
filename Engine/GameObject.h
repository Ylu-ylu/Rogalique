#pragma once

// #include "pch.h"
#include "TransformComponent.h"
#include <iostream>
#include <algorithm>
#include <memory>
#include <type_traits>
#include <utility>

namespace XYZEngine
{
class TransformComponent;

class GameObject
{
  public:
    GameObject();
    GameObject(std::string newName);

    ~GameObject();

    std::string GetName() const;
    void Print(int depth = 0) const;

    void Update(float deltaTime);
    void Render();

    template <typename T, typename... Args> T *AddComponent(Args &&...args)
    {
        static_assert(std::is_base_of_v<Component, T>, "T must be derived from Component");

        if constexpr (std::is_same_v<T, TransformComponent>)
        {
            if (GetComponent<TransformComponent>() != nullptr)
            {
                std::cout << "Can't add Transform, because it will break the engine loop." << std::endl;
                return nullptr;
            }
        }

        auto newComponent = std::make_unique<T>(this, std::forward<Args>(args)...);
        T *component = newComponent.get();
        components.push_back(std::move(newComponent));
        return component;
    }

    void RemoveComponent(Component *component)
    {
        components.erase(std::remove_if(components.begin(), components.end(),
                                        [component](const auto &owned) { return owned.get() == component; }),
                         components.end());
    }

    template <typename T> T *GetComponent() const
    {
        for (const auto &component : components)
        {
            if (auto casted = dynamic_cast<T *>(component.get()))
            {
                return casted;
            }
        }
        return nullptr;
    }

    template <typename T> T *GetComponentInChildren() const
    {
        T *component = GetComponent<T>();
        if (component != nullptr || children.size() == 0)
        {
            return component;
        }

        for (const auto &child : children)
        {
            T *childComponent = child->GetComponentInChildren<T>();
            if (childComponent != nullptr)
            {
                return childComponent;
            }
        }

        return nullptr;
    }

    template <typename T> std::vector<T *> GetComponents() const
    {
        std::vector<T *> result;
        for (const auto &component : components)
        {
            if (auto casted = dynamic_cast<T *>(component.get()))
            {
                result.push_back(casted);
            }
        }
        return result;
    }

    template <typename T> std::vector<T *> GetComponentsInChildren() const
    {
        std::vector<T *> result;
        for (const auto &component : GetComponents<T>())
        {
            result.push_back(component);
        }

        for (const auto &child : children)
        {
            for (const auto &childComponent : child->GetComponentsInChildren<T>())
            {
                result.push_back(childComponent);
            }
        }

        return result;
    }

    friend class GameWorld;
    friend class TransformComponent;

  private:
    std::string name;

    std::vector<GameObject *> children = {};
    std::vector<std::unique_ptr<Component>> components;

    void AddChild(GameObject *child);
    void RemoveChild(GameObject *child);
};
} // namespace XYZEngine

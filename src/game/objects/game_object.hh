#pragma once

#include "game/components/component.hh"

/**
 * The base class of all objects in the game world.
 */
class GameObject {
public:
  virtual ~GameObject() = default;

  virtual auto Init(Config* config) -> bool = 0;
  virtual void Update(double delta) = 0;
  virtual void Draw(class SDL_Renderer* renderer) = 0;
};

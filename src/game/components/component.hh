#pragma once

#include "game/configs/config.hh"

class Component {
public:
  Component() = default;
  virtual ~Component() = default;
  Component(Component const&) = default;
  Component(Component&&) = default;
  auto operator=(Component const&) -> Component& = default;
  auto operator=(Component&&) -> Component& = default;

  virtual auto Init(Config* config) -> bool = 0;
  virtual void Update(double delta) = 0;
  virtual void Draw(class SDL_Renderer* renderer) {}
};

// TODO: How do we design a common interface so that all kinds of components can
// initialize with their own data?

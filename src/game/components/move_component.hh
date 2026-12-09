#pragma once

#include "component.hh"
#include "base/types.hh"

class MoveComponent : public Component {
public:
  auto Init(Config* config) -> bool override;
  void Update(double delta) override;

private:
  Position _pos;
  Direction _dir;
  float _speed = 0;

  static constexpr Direction LEFT = {.X = -1, .Y = 0};
  static constexpr Direction RIGHT = {.X = 1, .Y = 0};
  static constexpr Direction UP = {.X = 0, .Y = -1};
  static constexpr Direction DOWN = {.X = 0, .Y = 1};
};

#pragma once

#include "component.hh"
#include "base/types.hh"

class MoveComponent : public Component {
public:
  auto Init(Config* config) -> bool override;
  void Update(double delta) override;
  void SetIntendedDirection(Direction dir) { _intended_dir = dir; }
  [[nodiscard]] auto GetDirection() const -> Direction { return _dir; }
  [[nodiscard]] auto GetPosition() const -> Position { return _pos; }

  static constexpr Direction LEFT = {.X = -1, .Y = 0};
  static constexpr Direction RIGHT = {.X = 1, .Y = 0};
  static constexpr Direction UP = {.X = 0, .Y = -1};
  static constexpr Direction DOWN = {.X = 0, .Y = 1};

private:
  /**
   * Position in the game world.
   */
  Position _pos;
  /**
   * Currently moving in this direction.
   */
  Direction _dir;
  /**
   * Intended moving direction. Only used at the beginning of each tick. This
   * component should only tick after this gets updated.
   */
  Direction _intended_dir;
  /**
   * Moving speed in pixels per second.
   */
  float _speed = 0;
};

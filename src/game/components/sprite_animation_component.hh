#pragma once

#include <vector>
#include <utility>

#include "component.hh"
#include "base/sprite_animation.hh"

class MoveComponent;

class SpriteAnimationComponent : public Component {
public:
  auto Init(Config* config) -> bool override;
  void Update(double delta) override;
  void Draw(class SDL_Renderer* renderer) override;
  auto GetCurrentSpriteAnimation() -> SpriteAnimation*;
  void SetMoveComponent(MoveComponent* move_component) {
    _move_component = move_component;
  }

private:
  /**
   * Sprite animations for different directions.
   */
  std::vector<SpriteAnimation> _animations;
  /**
   * Drawing size in pixels.
   */
  std::pair<int, int> _size;
  /**
   * Associated move component, may be null.
   */
  MoveComponent* _move_component = nullptr;
};

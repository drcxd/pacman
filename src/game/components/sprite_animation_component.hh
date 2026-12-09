#pragma once

#include <vector>
#include <utility>

#include "component.hh"
#include "base/sprite_animation.hh"

class SpriteAnimationComponent : public Component {
public:
  auto Init(Config* config) -> bool override;
  void Update(double delta) override;

private:
  std::vector<SpriteAnimation> _animations;
  std::pair<int, int> _size;
};

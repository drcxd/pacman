#pragma once

#include <memory>

#include "game_object.hh"

class PlayerObject : public GameObject {
public:
  PlayerObject();
  ~PlayerObject() override;
  auto Init(Config* config) -> bool override;
  void Update(double delta) override;
  void Draw(class SDL_Renderer* renderer) override;

private:
  void update_intended_direction();
  std::unique_ptr<class MoveComponent> _move;
  std::unique_ptr<class SpriteAnimationComponent> _sprite_anim;
};

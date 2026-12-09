#include "player_object.hh"
#include "game/configs/player_object_config.hh"
#include "game/components/move_component.hh"
#include "game/components/sprite_animation_component.hh"

PlayerObject::PlayerObject() = default;
PlayerObject::~PlayerObject() = default;

auto PlayerObject::Init(Config* config) -> bool {
  if (auto* player_config = config->TryCastTo<PlayerObjectConfig>()) {
    _move = std::make_unique<MoveComponent>();
    if (_move->Init(&player_config->MoveComponent)) {
      _sprite_anim = std::make_unique<SpriteAnimationComponent>();
      if (_sprite_anim->Init(&player_config->SpriteAnimationComponent)) {
        return true;
      }
    }
  }
  return false;
}

void PlayerObject::Update(double delta) {
  _move->Update(delta);
  _sprite_anim->Update(delta);
}

void PlayerObject::Draw(class SDL_Renderer* renderer) {
  // TODO: sprite animation component requires the location to draw, however,
  // the location is stored in the move component. Should we send the location
  // to the sprite animation component? Or should we make the sprite animation
  // component expose the texture?
}

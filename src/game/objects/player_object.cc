#include "player_object.hh"
#include "game/configs/player_object_config.hh"
#include "game/components/move_component.hh"
#include "game/components/sprite_animation_component.hh"
#include "game/input_handler.hh"

PlayerObject::PlayerObject() = default;
PlayerObject::~PlayerObject() = default;

auto PlayerObject::Init(Config* config) -> bool {
  if (auto* player_config = config->TryCastTo<PlayerObjectConfig>()) {
    _move = std::make_unique<MoveComponent>();
    if (_move->Init(&player_config->Move)) {
      _sprite_anim = std::make_unique<SpriteAnimationComponent>();
      if (_sprite_anim->Init(&player_config->SpriteAnimation)) {
        _sprite_anim->SetMoveComponent(_move.get());
        return true;
      }
    }
  }
  return false;
}

void PlayerObject::Update(double delta) {
  update_intended_direction();
  _move->Update(delta);
  _sprite_anim->Update(delta);
}

void PlayerObject::Draw(class SDL_Renderer* renderer) {
  _sprite_anim->Draw(renderer);
}

void PlayerObject::update_intended_direction() {
  Direction new_dir = _move->GetDirection();
  if (InputHandler::IsKeyDown(SDL_SCANCODE_W)) {
    new_dir = MoveComponent::UP ;
  }
  if (InputHandler::IsKeyDown(SDL_SCANCODE_S)) {
    new_dir = MoveComponent::DOWN;
  }
  if (InputHandler::IsKeyDown(SDL_SCANCODE_A)) {
    new_dir = MoveComponent::LEFT;
  }
  if (InputHandler::IsKeyDown(SDL_SCANCODE_D)) {
    new_dir = MoveComponent::RIGHT;
  }
  _move->SetIntendedDirection(new_dir);
}

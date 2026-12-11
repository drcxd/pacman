#include "sprite_animation_component.hh"
#include "base/configs.hh"
#include "game/configs/sprite_anim_component_config.hh"
#include "game/components/move_component.hh"
#include "base/texture.hh"

auto SpriteAnimationComponent::Init(Config* config) -> bool {
  if (auto* anim_config = config->TryCastTo<SpriteAnimationComponentConfig>()) {
    _size = anim_config->Size;
    for (auto const& anim_name : anim_config->Animations) {
      SpriteAnimation anim;
      if (anim.Init(anim_name)) {
        _animations.emplace_back(std::move(anim));
      }
      else {
        return false;
      }
    }
    return true;
  }
  return false;
}

void SpriteAnimationComponent::Update(double delta) {
  if (auto* anim = GetCurrentSpriteAnimation()) {
    anim->Update(delta);
  }
}

// TODO: Check if EDir is defined in a proper location.
auto SpriteAnimationComponent::GetCurrentSpriteAnimation() -> SpriteAnimation* {
  if (_move_component != nullptr &&
      _animations.size() >= static_cast<int>(EDir::MAX)) {
    Direction dir = _move_component->GetDirection();
    if (dir == MoveComponent::LEFT) {
      return &_animations[static_cast<int>(EDir::LEFT)];
    }
    if (dir == MoveComponent::RIGHT) {
      return &_animations[static_cast<int>(EDir::RIGHT)];
    }
    if (dir == MoveComponent::UP) {
      return &_animations[static_cast<int>(EDir::UP)];
    }
    return &_animations[static_cast<int>(EDir::DOWN)];
  }
  if (!_animations.empty()) {
    return &_animations[0];
  }
  return nullptr;
}

void SpriteAnimationComponent::Draw(class SDL_Renderer* renderer) {
  // NOTE: Currently, this only works when there is an associated move
  // component. If not, then the owner of this component have to figure out how
  // to draw the sprite animation.
  if (_move_component != nullptr) {
    SDL_FRect dst;
    int size_x = _size.first;
    int size_y = _size.second;
    Position pos = _move_component->GetPosition();
    dst.w = size_x;
    dst.h = size_y;
    dst.x = pos.X - size_x / 2.0F;
    dst.y = pos.Y - size_y / 2.0F;

    if (SpriteAnimation* anim = GetCurrentSpriteAnimation()) {
      auto frame = anim->GetCurrentFrame();
      SDL_RenderTexture(renderer, frame.Texture->GetTexture(), &frame.Frame,
                        &dst);
    }
  }
}

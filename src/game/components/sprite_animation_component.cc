#include "sprite_animation_component.hh"
#include "game/configs/sprite_anim_component_config.hh"

auto SpriteAnimationComponent::Init(Config* config) -> bool {
  if (auto* anim_config = config->TryCastTo<SpriteAnimationComponentConfig>()) {
    _size = anim_config->Size;
    // TODO: init animations
    return true;
  }
  return false;
}

void SpriteAnimationComponent::Update(double delta) {
  // TODO: later
}

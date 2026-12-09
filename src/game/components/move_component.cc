#include "move_component.hh"

#include "game/configs/move_component_config.hh"

auto MoveComponent::Init(Config* config) -> bool {
  if (auto* move_config = config->TryCastTo<MoveComponentConfig>()) {
    // TODO: translate the position from tile to world.
    _speed = move_config->Speed;
    return true;
  }
  return false;
}

void MoveComponent::Update(double delta) {
  // TODO: later
}

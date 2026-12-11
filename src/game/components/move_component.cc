#include "move_component.hh"

#include "game/configs/move_component_config.hh"
#include "game/maze.hh"
#include "base/game_instance.hh"

auto MoveComponent::Init(Config* config) -> bool {
  if (auto* move_config = config->TryCastTo<MoveComponentConfig>()) {
    _pos =
        GameInstance::Get().GetMaze()->TilePosToWorldPos(move_config->Position);
    _speed = move_config->Speed;
    return true;
  }
  return false;
}

void MoveComponent::Update(double delta) {
  Direction new_dir = _intended_dir;
  if (auto const* maze = GameInstance::Get().GetMaze()) {
    double dist_delta = delta * _speed;
    Position dst = _pos;
    if (maze->CanMove(dst, new_dir, dist_delta)) {
      _pos = dst;
      _dir = new_dir;
    }
    else if (new_dir != _dir) { // try the old dir if they are different
      dst = _pos;
      if (maze->CanMove(dst, _dir, dist_delta)) {
        _pos = dst;
      }
    }
  }
}

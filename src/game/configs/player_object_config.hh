#pragma once

#include "config.hh"
#include "sprite_anim_component_config.hh"
#include "move_component_config.hh"

struct PlayerObjectConfig : public Config {
public:
  inline static ConfigType StaticType = ConfigType::PLAYER_OBJECT;
  PlayerObjectConfig() : Config(ConfigType::PLAYER_OBJECT) {}
  SpriteAnimationComponentConfig SpriteAnimationComponent;
  MoveComponentConfig MoveComponent;
};

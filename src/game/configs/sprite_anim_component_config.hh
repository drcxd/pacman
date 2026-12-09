#pragma once

#include <vector>
#include <string>
#include <utility>

#include "config.hh"

#include "json.hpp"

using nlohmann::json;

struct SpriteAnimationComponentConfig : public Config {
  inline static ConfigType StaticType = ConfigType::SPRITE_ANIM;
  SpriteAnimationComponentConfig() : Config(ConfigType::SPRITE_ANIM) {}
  std::vector<std::string> Animations;
  std::pair<int, int> Size;
};

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_DERIVED_TYPE_NON_INTRUSIVE(SpriteAnimationComponentConfig,
                                           Config, Animations, Size);

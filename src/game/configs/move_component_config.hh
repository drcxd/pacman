#pragma once

#include <utility>

#include "config.hh"

#include "json.hpp"

using nlohmann::json;

struct MoveComponentConfig : public Config {
  inline static ConfigType StaticType = ConfigType::MOVE;
  MoveComponentConfig() : Config(ConfigType::MOVE) {}
  float Speed = 0;
  std::pair<float, float> Position;
};

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_DERIVED_TYPE_NON_INTRUSIVE(MoveComponentConfig, Config, Speed,
                                           Position);

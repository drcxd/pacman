#pragma once

#include "json.hpp"

using nlohmann::json;

/**
 * Identifier for each kind of config object. Whenever a new config class is
 * added, we need to add a new enum value here. We can't do this with a virtual
 * function because we only care about data, not the operation.
 */
enum class ConfigType : unsigned char {
  NONE,
  PLAYER_OBJECT,
  SPRITE,
  SPRITE_ANIM,
  MOVE,
};


/**
 * Any `ConfigType` enum value need a matching serialization mapping here, so
 * serialization code knows how to map between string literals and enumeration
 * values.
 */
// NOLINTNEXTLINE
NLOHMANN_JSON_SERIALIZE_ENUM(ConfigType,
                             {{ConfigType::NONE, "NONE"},
                              {ConfigType::PLAYER_OBJECT, "PLAYER_OBJECT"},
                              {ConfigType::SPRITE, "SPRITE"},
                              {ConfigType::SPRITE_ANIM, "SPRITE_ANIM"},
                              {ConfigType::MOVE, "MOVE"}});

/**
 * The base class for all configurations for game objects and components. It use
 * the member type to identify the data it contains.
 */
struct Config {
public:
  ConfigType Type = ConfigType::NONE;

  explicit Config(ConfigType type) : Type(type) {}

  template <typename T> auto TryCastTo() -> T* {
    if (this->Type == T::StaticType) {
      return static_cast<T*>(this);
    }
    return nullptr;
  }
};

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Config, Type);

#pragma once

#include "SDL3/SDL_rect.h"
#include "json.hpp"

#include <string>
#include <vector>

using nlohmann::json;

struct SpriteAnimationConfig {
  std::string TextureName;
  double FramePerSecond = 1;
  std::vector<SDL_FRect> Frames;
};

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SDL_FRect, x, y, w, h);

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpriteAnimationConfig, TextureName,
                                   FramePerSecond, Frames);

enum class EDir : unsigned char {
  LEFT = 0,
  RIGHT,
  UP,
  DOWN,
  MAX,
};

struct ObjectConfig {
  std::vector<std::string> SpriteAnimations;
  /**
   * The the speed the object moves. Pixel per second.
   */
  float Speed = 0;
  /**
   * The object size in number of pixels.
   */
  std::pair<int, int> Size;
  /**
   * The object position in tiles. For example, (0.5, 0.5) means the object is
   * at the center of the tile on the first row and first column.
   */
  std::pair<float, float> Position;
};

struct MazeConfig {
  // Number of columns.
  int Column = 0;
  // Number of rows.
  int Row = 0;
  // The length of the sides of a tile in the source texture, in pixels.
  int TileSizeSrc = 0;
  // The length of the sides of a tile being rendered, in pixels.
  int TileSizeDst = 0;
  // The width of the margin on each tile's left and bottom in the source
  // texture, in pixels.
  int TileMargin = 0;
  // The number of tiles per row in the source texture.
  int TilesPerRow = 0;
  // The number of rows of each group of tiles. Different group of tiles should
  // only differ on color themes.
  int RowsPerGroup = 0;
  // The coordinate of top-left corner of the first tiles in the source texture.
  std::pair<int, int> TileStartLocation = {0, 0};
  // The name of the texture contains the tiles.
  std::string TextureName;
  // The mapping from each tile to its index in the vector of tiles in the
  // texture.
  std::vector<int> Tiles;
};

// NOLINTNEXTLINE(modernize-use-constraints)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MazeConfig, Column, Row, TileSizeSrc,
                                   TileSizeDst, TileMargin, TilesPerRow,
                                   RowsPerGroup, TileStartLocation, TextureName,
                                   Tiles);

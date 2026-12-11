#pragma once

#include "base/configs.hh"
#include "base/texture.hh"
#include "base/types.hh"

/**
 * A tiled maze.
 */
class Maze {
public:
  auto Init() -> bool;

  void Draw(class SDL_Renderer* renderer);

  /**
   * Return if an object can move `delta` units from `src` along `dir`. If
   * succeed, the corrected destination is passed back through `src`.
   */
  [[nodiscard]] auto CanMove(Position& src, Direction const& dir,
                             float delta) const -> bool;

  /**
   * Set `obj` to the player start location.
   */
  void SetToStart(class Object* obj);

  [[nodiscard]] auto TilePosToWorldPos(std::pair<float, float> tile_pos) const
      -> Position;

private:
  Texture const* _source = nullptr;

  /**
   * Width of the maze in pixels.
   */
  int _width = 0;
  /**
   * Height of the maze in pixels.
   */
  int _height = 0;

  MazeConfig _config;

  [[nodiscard]] auto computeTileSrcLocation(int group, int index) const
      -> std::pair<int, int>;

  [[nodiscard]] auto computeTileDstLocation(int index) const
      -> std::pair<float, float>;

  void computeNearestTile(Position pos, int* row, int* column) const;

  [[nodiscard]] auto isTileWalkable(int row, int column) const -> bool;

  [[nodiscard]] auto computeTileCenter(int row, int column) const -> Position;
};

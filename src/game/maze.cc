#include "maze.hh"

#include "SDL3/SDL_log.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "base/game_instance.hh"
#include "base/math.hh"
#include "game/object.hh"
#include "base/settings.hh"
#include "base/texture_manager.hh"

#include <algorithm>

namespace {
auto MoveTowards(float src, float dst, float delta) -> float {
  if (src < dst) {
    src += delta;
    src = std::min(src, dst);
  }
  else {
    src -= delta;
    src = std::max(src, dst);
  }
  return src;
}
} // namespace

auto Maze::computeTileSrcLocation(int group, int index) const
    -> std::pair<int, int> {
  std::pair<int, int> ret;
  int row = (group * _config.RowsPerGroup) + (index / _config.TilesPerRow);
  int column = index % _config.TilesPerRow;
  // For example, tiles start at (224, 0), each tile is 8 * 8 pixels, but has
  // one-pixel margin on its left and bottom.
  ret.first = _config.TileStartLocation.first +
              (column * (_config.TileSizeSrc + _config.TileMargin)) +
              _config.TileMargin;
  ret.second = _config.TileStartLocation.second +
               (row * (_config.TileSizeSrc + _config.TileMargin));
  return ret;
}

auto Maze::computeTileDstLocation(int index) const -> std::pair<float, float> {
  std::pair<float, float> ret;
  int row = index / _config.Column;
  int column = index % _config.Column;
  ret.first = _config.TileSizeDst * column;
  ret.second = _config.TileSizeDst * row;
  return ret;
}

void Maze::computeNearestTile(Position pos, int* row, int* column) const {
  *row = static_cast<int>(pos.Y / _config.TileSizeDst);
  *column = static_cast<int>(pos.X / _config.TileSizeDst);
}

auto Maze::isTileWalkable(int row, int column) const -> bool {
  bool ret = false;
  if (0 <= column && column < _config.Column && 0 <= row && row < _config.Row) {
    int index = (row * _config.Column) + column;
    if (0 <= index && index < _config.Tiles.size()) {
      ret = _config.Tiles[index] == -1;
    }
  }
  return ret;
}

auto Maze::computeTileCenter(int row, int column) const -> Position {
  return {.X = (_config.TileSizeDst / 2.0F) + (column * _config.TileSizeDst),
          .Y = (_config.TileSizeDst / 2.0F) + (row * _config.TileSizeDst),};
}

auto Maze::Init() -> bool {
  if (auto config = Settings::Get().GetMazeConfig()) {
    _config = config.value();
    _width = _config.Column * _config.TileSizeDst;
    _height = _config.Row * _config.TileSizeDst;
    _source = TextureManager::Get().GetTexture(_config.TextureName);
  }
  bool succeed = _source != nullptr;
  if (!succeed) {
    SDL_Log("Failed to initialize maze!");
  }
  return succeed;
}

void Maze::Draw(SDL_Renderer* renderer) {
  SDL_FRect src;
  src.h = src.w = _config.TileSizeSrc;
  SDL_FRect dst;
  dst.h = dst.w = _config.TileSizeDst;
  bool debug = GameInstance::Get().DebugDraw();
  for (int i = 0; i < _config.Tiles.size(); ++i) {
    int tile_index = _config.Tiles[i];
    auto dst_loc = computeTileDstLocation(i);
    dst.x = dst_loc.first;
    dst.y = dst_loc.second;
    if (tile_index >= 0) {
      auto src_loc = computeTileSrcLocation(1, tile_index); // TODO: hard-coded 1 here
      src.x = src_loc.first;
      src.y = src_loc.second;
      SDL_RenderTexture(renderer, _source->GetTexture(), &src, &dst);
      if (debug) {
        SDL_SetRenderDrawColorFloat(renderer, 1, 0, 0, 1);
        SDL_RenderRect(renderer, &dst);
      }
    }
    else {
      if (debug) {
        SDL_SetRenderDrawColorFloat(renderer, 0, 1, 0, 1);
        SDL_RenderRect(renderer, &dst);
      }
    }
  }
  if (GameInstance::Get().TruncateLocation()) {
    SDL_SetRenderDrawColorFloat(renderer, 0, 1, 0, 1);
    SDL_RenderPoint(renderer, _width / 2, _height / 2);
  }
}

auto Maze::CanMove(Position& src, Direction const& dir, float delta) const
    -> bool {
  Position old_src = src;
  src.MoveAlongDirection(dir, delta);
  bool truncate = GameInstance::Get().TruncateLocation();
  // round trip if we are moving across the boundary
  if (old_src.X >= 0 && src.X < 0 ||
      old_src.X < _width && src.X >= _width) {
    auto new_x = mod<float>(src.X, _width);
    src.X = new_x;
  }
  // find the nearest tile
  int row = 0;
  int column = 0;
  computeNearestTile(src, &row, &column);
  bool succeed = isTileWalkable(row, column);
  int next_row = row + dir.Y;
  int next_column = column + dir.X;
  next_column = mod<int>(next_column, _config.Column);
  bool IsNextWalkable = isTileWalkable(next_row, next_column);
  Position this_center = computeTileCenter(row, column);
  // pull back if next is not walkable and we are moving past the current center
  if (!IsNextWalkable) {
    if (dir.X != 0 && dir.X * (this_center.X - src.X) <= 0) {
      src.X = this_center.X;
      succeed = false;
    }
    else if (dir.Y != 0 && dir.Y * (this_center.Y - src.Y) <= 0) {
      src.Y = this_center.Y;
      succeed = false;
    }
  }

  if (succeed) {
    // if we are moving on X axis, then pull back on Y. Vice versa.
    if (dir.X != 0) {
      src.Y = MoveTowards(src.Y, this_center.Y, delta);
    }
    else if (dir.Y != 0) {
      src.X = MoveTowards(src.X, this_center.X, delta);
    }
  }
  return succeed;
}

void Maze::SetToStart(Object* obj) {
  // TODO: Remove this hard-coded starting location.
  obj->SetPosition({
      .X = static_cast<float>(14 * _config.TileSizeDst),
      .Y = (_config.TileSizeDst / 2.0F) + (23 * _config.TileSizeDst),
  });
}

auto Maze::TilePosToWorldPos(std::pair<float, float> tile_pos) const
    -> Position {
  Position world_pos;
  world_pos.X = tile_pos.first * _config.TileSizeDst;
  world_pos.Y = tile_pos.second * _config.TileSizeDst;
  return world_pos;
}

#pragma once
#include <raylib.h>
#include "../utility/util_structs.hpp"

namespace Global {

    extern std::unordered_map<TileType, Utils::TileData> tileSrcPositions;

    void setData();
}
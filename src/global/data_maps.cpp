#include "data_maps.hpp"

std::unordered_map<TileType, Utils::TileData> Global::tileSrcPositions;

void Global::setData() {

    tileSrcPositions[TileType::GRASS_TOP_CORNER_LEFT_BLOCK] = {0, 0};
    tileSrcPositions[TileType::GRASS_TOP_MIDDLE_BLOCK] = {1, 0};
    tileSrcPositions[TileType::GRASS_TOP_CORNER_RIGHT_BLOCK] = {2, 0};

    tileSrcPositions[TileType::GRASS_MIDDLE_LEFT_BLOCK] = {0, 1};
    tileSrcPositions[TileType::GRASS_MIDDLE_BLOCK] = {1, 1};
    tileSrcPositions[TileType::GRASS_MIDDLE_RIGHT_BLOCK] = {2, 1};

    tileSrcPositions[TileType::GRASS_BOTTOM_LEFT_BLOCK] = {0, 2};
    tileSrcPositions[TileType::GRASS_BOTTOM_MIDDLE_BLOCK] = {1, 2};
    tileSrcPositions[TileType::GRASS_BOTTOM_RIGHT_BLOCK] = {2, 2};
}
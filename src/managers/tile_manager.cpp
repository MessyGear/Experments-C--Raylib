#include "tile_manager.hpp"

TileManager::TileManager() {

}

TileManager::~TileManager() {

}

void TileManager::update(const Vector2 worldPos) {

    tileEditor.update(worldPos);

    for(Tile &tile : tiles) {

        tile.update();
    } 
}

void TileManager::draw() {

    for(Tile &tile : tiles) {

        tile.draw();
    }
}

void TileManager::move(const Vector2 movement) {

    for(Tile &tile : tiles) {

        tile.move({movement.x, movement.y});
    }
}

std::vector<Tile> &TileManager::giveTiles_r() {

    return tiles;
}

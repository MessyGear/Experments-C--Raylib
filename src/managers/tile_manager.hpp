#pragma once
#include <raylib.h>
#include <unordered_map>
#include <vector>
#include "../editors/tile_editor.hpp"
#include "../entity_classes/tile.hpp"

class TileManager {

    public:

        TileManager();
        ~TileManager();

        void update(const Vector2 worldPos);
        void draw();

        void move(const Vector2 movement);

        std::vector<Tile> &giveTiles();

    private:

        std::vector<Tile> tiles;

        TileEditor tileEditor = TileEditor(tiles);
};
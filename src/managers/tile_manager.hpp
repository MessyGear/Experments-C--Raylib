#pragma once
#include <raylib.h>
#include <unordered_map>
#include <vector>
#include "../editors/tile_editor.hpp"
#include "../entities/tile.hpp"

class TileManager {

    public:

        TileManager();
        ~TileManager();

        void update(const Vector2 worldPos);
        void draw();

        void move(const Vector2 movement);

        std::vector<Tile> &giveTiles_r();

    private:

        std::vector<Tile> tiles;

        TileEditor tileEditor = TileEditor(tiles);
};
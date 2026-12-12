#pragma once
#include <raylib.h>
#include <vector>
#include <math.h>
#include "../entity_classes/tile.hpp"
#include "tile_manager.hpp"

// Bored, Bored, Boredom.

class World {

    public:

        World();

        void update(const Vector2 cameraMovement);
        void draw();

        std::vector<Tile> &giveTiles();

        Vector2 &getWorldPos_r() { return worldPos; };
        Vector2 getWorldPos() { return worldPos; };

    private:

        TileManager tileManager;

        void updateContext(const Vector2 cameraMovement);
        
        bool enableTilePlacer = false;

        Vector2 worldPos = {0, 0};
};
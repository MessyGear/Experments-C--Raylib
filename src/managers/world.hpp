#pragma once
#include <raylib.h>
#include <vector>
#include <math.h>
#include "../entities/tile.hpp"
#include "tile_manager.hpp"
#include "particle_manager.hpp"
#include "../graphics/graphic_elements.hpp"

// Bored, Bored, Boredom.

class World {

    public:

        World(GraphicElements &graphicElements);

        void update(const Vector2 cameraMovement);
        void draw();

        std::vector<Tile> &giveTiles_r();

        Vector2 &getWorldPos_r() { return worldPos; };
        Vector2 getWorldPos() { return worldPos; };

        ParticleManager &giveParticleManager_r() { return particleManager; };

    private:

        TileManager tileManager;
        GraphicElements &graphicElements;

        ParticleManager particleManager;

        void updateContext(const Vector2 cameraMovement);
        
        bool enableTilePlacer = false;

        Vector2 worldPos = {0, 0};
};
#include "world.hpp"

World::World() {


}

void World::updateContext(const Vector2 cameraMovement) {

    // Camera movement is opposite to player movement -> Fake Scrolling used since the 1900s

    if(Utils::isSameXorY(cameraMovement, {0, 0})) {

        tileManager.move(cameraMovement);
    }

    tileManager.update(worldPos);
}

void World::update(const Vector2 cameraMovement) {

    updateContext(cameraMovement);

    if(Utils::isSameXorY(cameraMovement, {0, 0})) {

        worldPos.x += cameraMovement.x * GetFrameTime();
        worldPos.y += cameraMovement.y * GetFrameTime();
    }

#if DEBUG_ENABLED

    // if(IsKeyPressed(KEY_T))
    //     enableTilePlacer = !enableTilePlacer;

    // if(enableTilePlacer)
    //     dev_tilePlacer();

#endif
}

void World::draw() {

    tileManager.draw();
}

std::vector<Tile> &World::giveTiles() {

    return tileManager.giveTiles();
}

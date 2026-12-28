#include "world.hpp"

World::World(GraphicElements &graphicElements):
    graphicElements(graphicElements)
{


}

void World::updateContext(const Vector2 cameraMovement) {

    // Camera movement is opposite to player movement -> Fake Scrolling used since the 1900s

    if(Utils::isSameXorY(cameraMovement, {0, 0})) {

        tileManager.move(cameraMovement);
        graphicElements.move(cameraMovement);
    }

    tileManager.update(worldPos);
    graphicElements.update();
    particleManager.update();

    Particle newParticle(
        GetMousePosition(), 5.0f, 
        {
            (float) GetRandomValue(-200, 200) + GetMouseDelta().x * 3.0f,
            (float) GetRandomValue(-200, 200) + GetMouseDelta().y * 3.0f
        }
    );

    newParticle.draw();

    particleManager.emit(newParticle);
}

void World::update(const Vector2 cameraMovement) {

    updateContext(cameraMovement);

    if(Utils::isSameXorY(cameraMovement, {0, 0})) {

        worldPos.x += cameraMovement.x * GetFrameTime();
        worldPos.y += cameraMovement.y * GetFrameTime();
    }
}

void World::draw() {

    tileManager.draw();
    // particleManager.draw();
}

std::vector<Tile> &World::giveTiles_r() {

    return tileManager.giveTiles_r();
}

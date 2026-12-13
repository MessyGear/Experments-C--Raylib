#include "tile.hpp"

Tile::Tile(Vector2 position, TileType type): 
    Sprite({
        position.x, position.y, 
        (float) Textures::texture[ImageIndex::TILE].GetFrameSize().x, 
        (float) Textures::texture[ImageIndex::TILE].GetFrameSize().y
    }, ImageIndex::TILE)
{

    this->type = type;

    srcRect.x = Textures::texture[ImageIndex::TILE].GetFrameSize().x * Global::tileSrcPositions[type].srcPos.x;
    srcRect.y = Textures::texture[ImageIndex::TILE].GetFrameSize().y * Global::tileSrcPositions[type].srcPos.y;
}

void Tile::update() {

    updateHitBox();
}

void Tile::move(const Vector2 newVelocity) {

    velocity = newVelocity;

    object.x += velocity.x * GetFrameTime();
    object.y += velocity.y * GetFrameTime();

    velocity = {0, 0};
}

void Tile::draw() {

    DrawTextureRec(
        Textures::texture[ImageIndex::TILE].texture,
        srcRect, {std::floorf(object.x), std::floorf(object.y)},
        WHITE
    );

    // Utils::debugRect(hitBox);
}

void Tile::updateHitBox() {

    hitBox = {
        object.x,
        object.y,
        object.width,
        object.height,
    };
}

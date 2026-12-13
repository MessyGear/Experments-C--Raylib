#pragma once
#include <raylib.h>
#include "sprite.hpp"
#include <unordered_map>
#include "../utility/assets.hpp"
#include "../utility/utils.hpp"
#include "../global/data_maps.hpp"
#include "../global/vars.hpp"

class Tile : public Sprite {

    public:

        Tile(Vector2 position, TileType type);

        void update();
        void draw();
        void move(const Vector2 newVelocity);

        Rectangle getHitBox() const { return hitBox; };

        TileType getType() const { return type; };

    private:

        void updateHitBox();

        TileType type;
        Rectangle hitBox;
};
#pragma once
#include "sprite.hpp"
#include "../utility/utils.hpp"
#include "../utility/assets.hpp"
#include "../global/enums.hpp"
#include "../global/vars.hpp"
#include "tile.hpp"
#include <raylib.h>
#include <vector>
#include <math.h>

class Player : public Sprite {


    public:

        Player(Rectangle object, std::vector<Tile> &tiles);

        void update();
        void draw();

        Vector2 getVelocity() const { return velocity; };
        Vector2 getCameraMovement() const { return cameraMovement; };

        Rectangle &getObject_r() { return object; };
        Rectangle getObject() { return object; };

    private:

        void move();
        void handleAnimation();
        void handleFrameing();
        void addressInput();
        void handleDirection();

        void applyGravity();
        void updateHitBox();
        
        void collisionX();
        void collisionY();

        void moveCameraX();
        void moveCameraY();
        void updateCamera();

        Dir direction = Dir::LEFT;
        PlayerAnimState state = PlayerAnimState::IDLE;

        std::vector<Tile> &tiles;

        Rectangle cameraBox;
        Rectangle hitBox;

        Vector2 cameraMovement = {0, 0};
};
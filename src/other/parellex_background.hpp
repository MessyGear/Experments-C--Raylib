#pragma once
#include <raylib.h>
#include <utility>
#include "../utility/utils.hpp"
#include "../utility/util_structs.hpp"
#include "../utility/assets.hpp"
#include "../utility/benchmark.hpp"

class ParallexBackground {

    public:

        ParallexBackground();
        ~ParallexBackground();

        void update(const float movementX);
        void draw();

    private:

        // benchball!

        float backgroundPositionX[NUM_OF_PARLLEXES][NUM_OF_BACKGROUNDS] = {

            {0.0f, 0.0f, 0.0f, 0.0f},
            {
                (float) GetScreenWidth() - BACKGROUND_PIXEL_OFFSET, 
                (float) GetScreenWidth() - BACKGROUND_PIXEL_OFFSET, 
                (float) GetScreenWidth() - BACKGROUND_PIXEL_OFFSET, 
                (float) GetScreenWidth() - BACKGROUND_PIXEL_OFFSET
            }
        };
};
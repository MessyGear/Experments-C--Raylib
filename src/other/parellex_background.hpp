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

        // Try to prevent one pixel-shifts, works only half time, but good enough :)
        void wrapBackground(const int i, const int j, const float totalMovementX);

        void drawBackground(const float positionX, const int imageIndex) const;

        void shouldBackgroundBeRepositioned(
            const int parallexIndex, const int backgroundIndex, 
            const float movement
        );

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
#pragma once
#include <raylib.h>
#include "../utility/utils.hpp"
#include "../utility/util_structs.hpp"
#include "../utility/assets.hpp"

class ParallexBackground {

    public:

        ParallexBackground();
        ~ParallexBackground();

        void update();
        void draw();

    private:

        Vector2 backgroundPositions[2] = {
            {0, 0},
            {GetScreenWidth(), GetScreenHeight()}
        };

};
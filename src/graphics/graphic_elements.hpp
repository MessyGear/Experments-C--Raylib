#pragma once
#include <raylib.h>
#include <vector>
#include "../utility/util_structs.hpp"

// No gore here!

class GraphicElements {

    public:

        GraphicElements();
        ~GraphicElements();

        void update();

    private:

        std::vector<Rectangle> shadowBoxes = std::vector<Rectangle>(8);
        std::vector<Utils::LightSource> lightSources = std::vector<Utils::LightSource>(8);
};
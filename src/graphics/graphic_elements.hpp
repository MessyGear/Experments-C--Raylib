#pragma once
#include <raylib.h>
#include <vector>
#include "../utility/util_structs.hpp"
#include "../editors/graphics_editor.hpp"
#include "../global/enums.hpp"
#include "../global/vars.hpp"

// No gore here!

class GraphicElements {

    public:

        GraphicElements();
        ~GraphicElements();

        void update();
        void move(const Vector2 movement);

        std::vector<Rectangle> shadowBoxes;      
        std::vector<Utils::LightSource> lightSources;
    private:

        GraphicsEditor graphicsEditor = GraphicsEditor(shadowBoxes, lightSources);
};
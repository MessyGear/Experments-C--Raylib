#pragma once

// prevent recursion

#ifndef _GRAPHIC_ELEMENTS_HPP

    #define _GRAPHIC_ELEMENTS_HPP
    #include "../editors/graphics_editor.hpp"

    #ifndef _GRAPHICS_EDITOR_HPP
        #define _GRAPHICS_EDITOR_HPP
    #endif


#include <raylib.h>
#include <vector>
#include "../utility/util_structs.hpp"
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

        GraphicsEditor graphicsEditor;
};

#endif
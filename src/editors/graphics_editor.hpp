#pragma once


#ifndef _GRAPHICS_EDITOR_HPP
    #define _GRAPHICS_EDITOR_HPP

    class GraphicElements;

#include <raylib.h>
#include "../global/global_all.hpp"
#include "../utility/utils.hpp"
#include "../utility/util_structs.hpp"

// Handle graphics elements (Debug only)

class GraphicsEditor {

    public:

        GraphicsEditor(GraphicElements &graphicElements);
        ~GraphicsEditor();

        void update();

    private:

        GraphicElements &graphicElements;
};

#endif
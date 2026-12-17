#pragma once
#include <raylib.h>
#include "../graphics/graphic_elements.hpp"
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
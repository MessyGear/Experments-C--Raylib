#pragma once
#include <vector>
#include <raylib.h>
#include "../global/global_all.hpp"
#include "../utility/utils.hpp"
#include "../utility/util_structs.hpp"

// Handle graphics elements (Debug only)

class GraphicsEditor {

    public:

        GraphicsEditor(std::vector<Rectangle> &shadowBoxes, std::vector<Utils::LightSource> &lightSources);
        ~GraphicsEditor();

        void update();

    private:

        std::vector<Rectangle> &shadowBoxes;      
        std::vector<Utils::LightSource> &lightSources;
};
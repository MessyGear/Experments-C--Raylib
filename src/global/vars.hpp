#pragma once
#include <raylib.h>
#include "enums.hpp"
#include "../utility/util_structs.hpp"

#define GET_VAR_NAME(var) {#var}

// Don't do const #defines here!

namespace Global {

    extern Font font;

    // Did this for emphasis

    extern Rectangle THE_DEBUG_RECT;
    extern Vector2 THE_DEBUG_VECTOR;
    
    extern int selectedtileTypeIndex;

    extern bool hackerMode;
    extern int shaderIndex;

    extern FPSTYPE fpsType;
    extern float deltaTimeIt;
    extern const Color testColor;
    extern const int fontSize;

    extern bool writeData;
    extern bool readData;

    extern GraphicElementsType graphicElementsTypeSelected;

    extern Utils::LightSource *selectedLightSource_p;
    extern Rectangle *selectedShadowBox_p;
    extern bool addLightSource;
    extern bool addShadowBox;

    extern bool showAllShadowBoxesDebug;
    extern bool showAllLightSourcesDebug;

    extern bool deleteSelectedGraphicElement;
}
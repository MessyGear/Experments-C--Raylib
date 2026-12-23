#pragma once
#include <raylib.h>
#include "enums.hpp"
#include "../utility/util_structs.hpp"

#define GET_VAR_NAME(var) {#var}

// Don't do const #defines here!

namespace Global {

    inline Font font;

    // Did this for emphasis

    inline Rectangle THE_DEBUG_RECT = {0, 0, 0, 0};
    inline Vector2 THE_DEBUG_VECTOR = {0, 0};
    
    inline int selectedtileTypeIndex = 0;

    inline bool hackerMode = false;
    inline int shaderIndex = 8;

    inline FPSTYPE fpsType = FPSTYPE::SIXTY_FPS;
    inline float deltaTimeIt = 0.0f;
    inline const int fontSize = 20;

    inline bool writeData = false;
    inline bool readData = false;

    inline GraphicElementsType graphicElementsTypeSelected = GraphicElementsType::SHADOW_BOXES;

    inline Utils::LightSource *selectedLightSource_p = nullptr;
    inline Rectangle *selectedShadowBox_p = nullptr;
    inline bool addLightSource = false;
    inline bool addShadowBox = false;

    inline bool showAllShadowBoxesDebug = false;
    inline bool showAllLightSourcesDebug = false;

    inline bool deleteSelectedGraphicElement = false;
}
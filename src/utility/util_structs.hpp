#pragma once
#include <raylib.h>
#include "assets.hpp"

namespace Utils {

    struct iVector2 {

        int x;
        int y;
    };

    struct iVector3 {

        int x;
        int y;
        int z;
    };
    
    struct iRectangle {

        int x;
        int y;
        int width;
        int height;
    };

    struct TileData {

        Utils::iVector2 srcPos;
        ImageIndex imageIndex = ImageIndex::TILE;
    };

    struct cVector3 {
        float r;
        float g;
        float b;
    };

    struct LightSource {

        Vector2 position;
        cVector3 color;
    };
}
#pragma once
#include <raylib.h>
#include <map>
#include <math.h>
#include "utils.hpp"

enum class ImageIndex {
    
    PLAYER = 0,
    TILE,
    GUI_PLATE,
    BACKGROUND_1,
    BACKGROUND_2,
    BACKGROUND_3,
    BACKGROUND_4,
};

// storing both vs and fs together

enum class ShaderIndex {

    DEFAULT = 0,
    GREYSCALE,
    FOG,
    BLUR,
    BLOOM_FŬSI,
    DOWN_SAMPLING,
    UP_SAMPLING,
    WAVE,
    RAYTACER,
    REMOVE_BLACK
};

enum class UniformIndex {

    DOWN_SAMPLE_TEXTURE_SIZE = 0,
    UP_SAMPLE_TEXTURE_SIZE,

    FOG_WINDOW_SIZE,
    FOG_POS,
    FOG_TIME,

    BLUR_AXIS,

    WAVE_RESOLUTION,
    WAVE_TIME,

    // It the only way I could think of

    RAYTRACER_WINDOW_SIZE,
    RAYTRACER_MOUSE_POS,
    RAYTRACER_TIME,
    
    RAYTRACER_NUM_OF_LIGHTS,

    RAYTRACER_LIGHT_1_POS,
    RAYTRACER_LIGHT_1_COLOR,
    RAYTRACER_LIGHT_2_POS,
    RAYTRACER_LIGHT_2_COLOR,
    RAYTRACER_LIGHT_3_POS,
    RAYTRACER_LIGHT_3_COLOR,
    RAYTRACER_LIGHT_4_POS,
    RAYTRACER_LIGHT_4_COLOR,
    RAYTRACER_LIGHT_5_POS,
    RAYTRACER_LIGHT_5_COLOR,
    RAYTRACER_LIGHT_6_POS,
    RAYTRACER_LIGHT_6_COLOR,
    RAYTRACER_LIGHT_7_POS,
    RAYTRACER_LIGHT_7_COLOR,
    RAYTRACER_LIGHT_8_POS,
    RAYTRACER_LIGHT_8_COLOR,

    RAYTRACER_NUM_OBJECTS,

    RAYTRACER_RECT_1,
    RAYTRACER_RECT_2,
    RAYTRACER_RECT_3,
    RAYTRACER_RECT_4,
    RAYTRACER_RECT_5,
    RAYTRACER_RECT_6,
    RAYTRACER_RECT_7,
    RAYTRACER_RECT_8,
};

struct Uniform {

    int loc;
    void *data;
    std::string name;
    ShaderIndex shader;
};

struct TextureData {
    
    Texture2D texture;
    Vector2 amountOfFrames;

    Vector2 GetFrameSize() {

       return {texture.width / amountOfFrames.x, texture.height / amountOfFrames.y};
    }
};

namespace AssetsLoader {

    void load();
}

namespace Textures {
    
    extern std::map<ImageIndex, TextureData> texture;

    void loadTextures();

    Texture2D getScaledTexture(std::string path, int scale);
}

namespace Shaders {

    extern std::map<ShaderIndex, Shader> shader;
    extern std::map<UniformIndex, Uniform> uniforms;

    // Using fast calling reg

    void __stdcall  compileShaders();

    void _getUniforms();
    void _setUniformsStr();
}
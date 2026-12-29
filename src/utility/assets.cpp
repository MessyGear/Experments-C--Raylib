#include "assets.hpp"

std::map<ImageIndex, TextureData> Textures::texture;

void Textures::loadTextures() {

    texture[ImageIndex::PLAYER] = {

        LoadTexture(IMAGE_PLAYER_PATH),
        IMAGE_PLAYER_MAX_FRAMES
    };

    texture[ImageIndex::TILE] = {

        LoadTexture(IMAGE_TILE_PATH),
        IMAGE_TILE_MAX_FRAMES
    };

    texture[ImageIndex::GUI_PLATE] = {

        getScaledTexture(IMAGE_GUI_PLATE_PATH, GUI_SCALE),
        IMAGE_GUI_PLATE_MAX_FRAMES
    };

    texture[ImageIndex::BACKGROUND_1] = {

        LoadTexture((IMAGE_BACKROUNDS_PATH + (std::string) "1.png").c_str()),
        IMAGE_BACKROUNDS_MAX_FRAMES
    };

    texture[ImageIndex::BACKGROUND_2] = {

        LoadTexture((IMAGE_BACKROUNDS_PATH + (std::string) "2.png").c_str()),
        IMAGE_BACKROUNDS_MAX_FRAMES
    };

    texture[ImageIndex::BACKGROUND_3] = {

        LoadTexture((IMAGE_BACKROUNDS_PATH + (std::string) "3.png").c_str()),
        IMAGE_BACKROUNDS_MAX_FRAMES
    };

    texture[ImageIndex::BACKGROUND_4] = {

        LoadTexture((IMAGE_BACKROUNDS_PATH + (std::string) "4.png").c_str()),
        IMAGE_BACKROUNDS_MAX_FRAMES
    };
}

Texture2D Textures::getScaledTexture(std::string path, int scale) {

    // Using CPU up-scaling

    Image image = LoadImage(path.c_str());

    ImageResize(&image, std::floorf(image.width) * scale, std::floorf(image.height) * scale);

    Texture2D texture = LoadTextureFromImage(image);

    UnloadImage(image);

    return texture;
}

std::map<ShaderIndex, Shader> Shaders::shader;
std::map<UniformIndex, Uniform> Shaders::uniforms;

// Shaders are complied at runtime, no cache / binary shaders used

void __stdcall Shaders::compileShaders() {

    // There is no Vertex shader, we use default raylib vertex, please don't make your own

    shader[ShaderIndex::DEFAULT] = LoadShader(RAYLIB_SHADER, RAYLIB_SHADER);

    shader[ShaderIndex::GREYSCALE] = LoadShader(RAYLIB_SHADER, GREYSCALE_FRAG_PATH);
    shader[ShaderIndex::FOG] = LoadShader(RAYLIB_SHADER, FOG_FRAG_PATH);
    shader[ShaderIndex::BLUR] = LoadShader(RAYLIB_SHADER, BLUR_FRAG_PATH);
    shader[ShaderIndex::BLOOM_FŬSI] = LoadShader(RAYLIB_SHADER, BLOOM_FŬSI_FRAG_PATH);

    shader[ShaderIndex::DOWN_SAMPLING] = LoadShader(RAYLIB_SHADER, DOWN_SAMPLING_FRAG_PATH);
    shader[ShaderIndex::UP_SAMPLING] = LoadShader(RAYLIB_SHADER, UP_SAMPLING_FRAG_PATH);

    shader[ShaderIndex::WAVE] = LoadShader(RAYLIB_SHADER, WAVE_FRAG_PATH);

    shader[ShaderIndex::RAYTACER] = LoadShader(RAYLIB_SHADER, RAYTRACER_FRAG_PATH);
    shader[ShaderIndex::REMOVE_BLACK] = LoadShader(RAYLIB_SHADER, REMOVE_BLACK_PATH);

    _getUniforms();
}

void Shaders::_getUniforms() {

    _setUniformsStr();

    for(int i = 0; i < uniforms.size(); i++) {

        const UniformIndex unifromIndex = (UniformIndex) i;

        uniforms[unifromIndex].loc = GetShaderLocation(
            Shaders::shader[uniforms[unifromIndex].shader], 
            uniforms[unifromIndex].name.c_str()
        );
    }
}

void Shaders::_setUniformsStr() {

    uniforms[UniformIndex::DOWN_SAMPLE_TEXTURE_SIZE] = {
        LOCATION_NULL, nullptr, "textureSize", ShaderIndex::DOWN_SAMPLING
    };
    uniforms[UniformIndex::UP_SAMPLE_TEXTURE_SIZE] = {
        LOCATION_NULL, nullptr, "textureSize", ShaderIndex::UP_SAMPLING
    };
    uniforms[UniformIndex::FOG_WINDOW_SIZE] = {
        LOCATION_NULL, nullptr, "screenSize", ShaderIndex::FOG
    };
    uniforms[UniformIndex::FOG_POS] = {
        LOCATION_NULL, nullptr, "position", ShaderIndex::FOG
    };
    uniforms[UniformIndex::FOG_TIME] = {
        LOCATION_NULL, nullptr, "time", ShaderIndex::FOG
    };
    uniforms[UniformIndex::BLUR_AXIS] = {
        LOCATION_NULL, nullptr, "axis", ShaderIndex::BLUR
    };
    uniforms[UniformIndex::WAVE_RESOLUTION] = {
        LOCATION_NULL, nullptr, "iResolution", ShaderIndex::WAVE
    };
    uniforms[UniformIndex::WAVE_TIME] = {
        LOCATION_NULL, nullptr, "iTime", ShaderIndex::WAVE
    };
    uniforms[UniformIndex::RAYTRACER_WINDOW_SIZE] = {
        LOCATION_NULL, nullptr, "iResolution", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_TIME] = {
        LOCATION_NULL, nullptr, "iTime", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_MOUSE_POS] = {
        LOCATION_NULL, nullptr, "iMousePos", ShaderIndex::RAYTACER
    };

    // Lights, Camera, Action!

    uniforms[UniformIndex::RAYTRACER_NUM_OF_LIGHTS] = {
        LOCATION_NULL, nullptr, "iNumOfLights", ShaderIndex::RAYTACER
    };

    uniforms[UniformIndex::RAYTRACER_LIGHT_1_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[0].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_1_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[0].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_2_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[1].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_2_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[1].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_3_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[2].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_3_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[2].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_4_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[3].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_4_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[3].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_5_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[4].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_5_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[4].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_6_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[5].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_6_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[5].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_7_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[6].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_7_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[6].color", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_8_POS] = {
        LOCATION_NULL, nullptr, "iLightSources[7].position", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_LIGHT_8_COLOR] = {
        LOCATION_NULL, nullptr, "iLightSources[7].color", ShaderIndex::RAYTACER
    };

    // There's the Objects, Yum!

    uniforms[UniformIndex::RAYTRACER_NUM_OBJECTS] = {
        LOCATION_NULL, nullptr, "iNumOfObjects", ShaderIndex::RAYTACER
    };

    uniforms[UniformIndex::RAYTRACER_RECT_1] = {
        LOCATION_NULL, nullptr, "iObjects[0]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_2] = {
        LOCATION_NULL, nullptr, "iObjects[1]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_3] = {
        LOCATION_NULL, nullptr, "iObjects[2]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_4] = {
        LOCATION_NULL, nullptr, "iObjects[3]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_5] = {
        LOCATION_NULL, nullptr, "iObjects[4]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_6] = {
        LOCATION_NULL, nullptr, "iObjects[5]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_7] = {
        LOCATION_NULL, nullptr, "iObjects[6]", ShaderIndex::RAYTACER
    };
    uniforms[UniformIndex::RAYTRACER_RECT_8] = {
        LOCATION_NULL, nullptr, "iObjects[7]", ShaderIndex::RAYTACER
    };
}

void AssetsLoader::load() {

    Textures::loadTextures();
    Shaders::compileShaders();
}

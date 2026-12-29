#pragma once
#include <raylib.h>
#include <iostream>
#include <unordered_map>
#include <assert.h>
#include <fstream>
#include "../global/enums.hpp"

/*
    Disable this if you don't have RenderDoc installed on your pc.
    This is just used for debugging purposes. (Only Works on Windows) 
    Check Json file for more info

    In: #define ENABLE_RENDERDOC true 
    Replace with: with #define ENABLE_RENDERDOC false
*/



#if DEBUG_ENABLED && _WIN32

    #define ENABLE_RENDERDOC true
#else

    #define ENABLE_RENDERDOC false
#endif

#define EMPTY_RECT (Rectangle) {0, 0, 0, 0}
#define WH_EMPTY_RECT (Rectangle) {0, 0, TILE_SIZE, TILE_SIZE}

#define DEBUG_COLOR (Color) {255, 0, 0, 100}
#define DEBUG_COLOR2 (Color) {255, 255, 0, 100}

#define SAVY_YELLOW (Color) {255, 209, 157, 255}
#define MOUSE_BROWN (Color) {163, 90, 66, 255}
#define SAVY_BROWN (Color) {215, 147, 106, 255}
#define DARK_BROWN (Color) {181, 108, 78, 255}

#define FONT_SIZE 30
#define FONT_SPACING 1
#define SLOT_SIZE 120

#define STACK_SIZE 255

// 200 Tiles -> World Size

#define WORLD_SIZE 200

struct Input {

    bool goingLeft;
    bool goingRight;
    bool isJumping;
};

Input getInput();


namespace Utils {


    Rectangle getScreenRect();
    Vector2 getScreenSizeV();

    Vector2 getMousePosForOpenGL();

    std::string formatZeros(int num, int width);

    bool isSameXY(const Rectangle aObject, const Rectangle bObject);
    bool isSameXY(const Vector2 aObject, const Vector2 bObject);
    bool isSameXY(const Vector2 aObject, const Vector2 bObject, const Vector2 bObject2);

    bool isSameXorY(const Vector2 aObject, const Vector2 bObject);

    void collisionActionX(Rectangle &aObject, const Rectangle ahitBox, const Rectangle bHitBox, Vector2 &aVelocity, bool resetVelocity = true);
    void collisionActionY(Rectangle &aObject, const Rectangle ahitBox, const Rectangle bHitBox, Vector2 &aVelocity, bool resetVelocity = true);
    
    std::string toString(int num);

    void debugRect(Rectangle object);

    void exitApp(const std::string errorInfo);

    Vector2 convertToGLCoords(const Vector2 object);
    Vector3 convertToGLColor(const Vector3 color);

    Rectangle convertToGLRect(const Rectangle object);

    Color getRandomColor();

    Color subtractColorsExcludeAlpha(Color color1, Color color2);
} 


enum LogType {

    APP_ERROR = 0,
    WARNING,
    INFO
};

// sick of std::cout <<

namespace Terminal {

    void log(std::string data, LogType logtype = INFO);

    void clear();
}

namespace Mouse {

    bool isHovering(const Rectangle object);
    bool isClickedL(const Rectangle object);
    bool isClickedR(const Rectangle object);
    
    bool isClickedOnceR(const Rectangle object);
    bool isClickedOnceL(const Rectangle object);


    bool isClickedLforCircle(const Vector2 position, const float radius = 20.0f);
}

// constants

#define GUI_SCALE 2

#define MAX_AMOUNT_OF_IMAGES 2

#define IMAGE_PLAYER_PATH "../assets/player/mushroom.png"
#define IMAGE_PLAYER_MAX_FRAMES (Vector2) {8, 2}

#define IMAGE_TILE_PATH "../assets/tiles/tileset.png"
#define IMAGE_TILE_MAX_FRAMES (Vector2) {16, 16}

#define IMAGE_GUI_PLATE_PATH "../assets/ui/gui_plates.png"
#define IMAGE_GUI_PLATE_MAX_FRAMES (Vector2) {6, 10}

#define IMAGE_BACKROUNDS_PATH "../assets/background/"
#define IMAGE_BACKROUNDS_MAX_FRAMES (Vector2) {1, 1}

#define PLAYER_IDLE_FRAME_DURATION 0.1f
#define PLAYER_IDLE_MAX_FRAMES 7

#define PLAYER_WALK_FRAME_DURATION 0.07f
#define PLAYER_WALK_MAX_FRAMES 8

#define PLAYER_SPEED 500
#define PLAYER_JUMP_SPEED -1000
#define GRAVITY 1800

#define TILE_WALL_HITBOX_ADJ (Rectangle) {0, 188, 0, -190}
#define PLAYER_HITBOX_ADJ (Rectangle) {93, 93, -49, -5}
#define COL_ADJUST 0.1f
#define CAMERA_BOX_ADJ (Rectangle) {170, 268, 400, 400}

#define DATA_PATH "../data/dat.json"
#define JSON_INDENT 4

#define GREYSCALE_FRAG_PATH (const char *) "../shaders/greyscale.frag"
#define FOG_FRAG_PATH (const char *) "../shaders/fog.frag"
#define BLUR_FRAG_PATH (const char *) "../shaders/blur.frag"
#define BLOOM_FŬSI_FRAG_PATH (const char *) "../shaders/bloom_fusi.frag"

#define UP_SAMPLING_FRAG_PATH (const char *) "../shaders/up_sampling.frag"
#define DOWN_SAMPLING_FRAG_PATH (const char *) "../shaders/down_sampling.frag"

#define WAVE_FRAG_PATH (const char *) "../shaders/wave.frag"

#define RAYTRACER_FRAG_PATH (const char *) "../shaders/raytracer.frag"
#define REMOVE_BLACK_PATH (const char *) "../shaders/remove_black.frag"


#define HORIZONTAL_VEC (Vector2) {1.0f, 0.0f} 
#define VERTICAL_VEC (Vector2) {0.0f, 1.0f} 

#define MAX_PARTICLES 255

#define PARLLEX_ACCELERATION 0.05f
#define BACKGROUND_CLOUD_SPEED 463.0f

#define BACKGROUND_CLOUD_INDEX 1

#define BACKGROUND_PIXEL_OFFSET 10.0f
#define BACKGROUND_PIXEL_OFFSCREEN_OFFSET 38.0f

#define NUM_OF_BACKGROUNDS 4
#define NUM_OF_PARLLEXES 2

#define RAYLIB_SHADER 0

// Min of 4. Going lower, will crash 100% certain. This will only give +1-5fps. So no point.
#define NUM_OF_RENDER_BUFFERS 7

#define TARGET_BUFFER 0

#define PLAYER_LIGHT_OFFSET (Vector2) {45.0f, -45.0f}

#define LOCATION_NULL -1

#define PLAYER_PIXEL_OFFSET 5

#define SHADOW_BOXES_START_INDEX 29

#define LIGHT_POS_START_INDEX 12
#define LIGHT_POS_STRIDE 2

#ifdef DEBUG_ENABLED
    #define FONT_SIZE_FOR_NUK 20
#endif
#pragma once

enum class FPSTYPE {

   THIRTY_FPS = 0, // Can't write nums in enum!
   SIXTY_FPS,
   HUNDRED_AND_TWENTY_FPS,
   MAXFPS
};

enum class Dir {

    LEFT = 0,
    RIGHT
};

enum class PlayerAnimState {

    IDLE = 0,
    WALK
};

enum class GraphicElementsType {

    SHADOW_BOXES,
    LIGHT_SOURCES
};

enum class TileType {

    GRASS_TOP_CORNER_LEFT_BLOCK = 0,
    GRASS_TOP_MIDDLE_BLOCK,
    GRASS_TOP_CORNER_RIGHT_BLOCK,

    GRASS_MIDDLE_LEFT_BLOCK,
    GRASS_MIDDLE_BLOCK,
    GRASS_MIDDLE_RIGHT_BLOCK,

    GRASS_BOTTOM_LEFT_BLOCK,
    GRASS_BOTTOM_MIDDLE_BLOCK,
    GRASS_BOTTOM_RIGHT_BLOCK,
};

enum class ParticleType {

    NORMAL = 0,
    PIECE_OF_LOAF
};
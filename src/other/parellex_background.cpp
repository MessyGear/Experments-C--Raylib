#include "parellex_background.hpp"

// I'm soo tried

ParallexBackground::ParallexBackground() {

}

ParallexBackground::~ParallexBackground() {

}

void ParallexBackground::update(const float movementX) {

    // Move clouds (Moves Left)

    backgroundPositionX[0][1] += BACKGROUND_CLOUD_SPEED * GetFrameTime();
    backgroundPositionX[1][1] += BACKGROUND_CLOUD_SPEED * GetFrameTime();

    for(int i = 0; i < NUM_OF_PARLLEXES; i++) {
        for(int j = 0; j < NUM_OF_BACKGROUNDS; j++) {

            backgroundPositionX[i][j] += movementX * j * GetFrameTime() * PARLLEX_ACCELERATION;

            // when going left it goes right
            if(backgroundPositionX[i][j] + GetScreenWidth() <= 0.0f) {

                backgroundPositionX[i][j] = GetScreenWidth() - BACKGROUND_PIXEL_OFFSCREEN_OFFSET;
            } 

            // when going right it goes left
            if(backgroundPositionX[i][j] >= GetScreenWidth()) {

                backgroundPositionX[i][j] = -GetScreenWidth() + BACKGROUND_PIXEL_OFFSCREEN_OFFSET;
            }
        }
    }

}

void ParallexBackground::draw() {
    
    /*
    
        1. -> Sky
        2. -> clouds
        3. -> Mountain
        4. -> Grass
    */

    for(int j = (int) ImageIndex::BACKGROUND_1; j < 1 + (int) ImageIndex::BACKGROUND_4; j++) {

        DrawTexturePro(
            Textures::texture[(ImageIndex) j].texture,
            {
                0.0f, 0.0f,
                (float) Textures::texture[(ImageIndex) j].texture.width,
                (float) Textures::texture[(ImageIndex) j].texture.height,
            },
            {
                backgroundPositionX[0][j - (int) ImageIndex::BACKGROUND_1], 
                0.0f,
                (float) GetScreenWidth(),
                (float) GetScreenHeight(),
            }, 
            {0.0f, 0.0f}, 0.0f, WHITE
        );

        DrawTexturePro(
            Textures::texture[(ImageIndex) j].texture,
            {
                0.0f, 0.0f,
                (float) Textures::texture[(ImageIndex) j].texture.width,
                (float) Textures::texture[(ImageIndex) j].texture.height,
            },
            {
                backgroundPositionX[1][j - (int) ImageIndex::BACKGROUND_1], 
                0.0f,
                (float) GetScreenWidth(),
                (float) GetScreenHeight(),
            }, 
            {0.0f, 0.0f}, 0.0f, WHITE
        );
    }
}

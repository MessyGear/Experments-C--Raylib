#include "parellex_background.hpp"

// I'm soo tried

ParallexBackground::ParallexBackground() {

}

ParallexBackground::~ParallexBackground() {

}

// This took me 2 days to figure it out. (Most time spent on ...)

void ParallexBackground::update(const float movementX) {

    
    for(int i = 0; i < NUM_OF_PARLLEXES; i++) {
        for(int j = 0; j < NUM_OF_BACKGROUNDS; j++) {
            
            float totalMovement = movementX;
            // when going left it goes right
            // if(backgroundPositionX[i][j] + GetScreenWidth() < 0.0f) {

            //     backgroundPositionX[i][j] = 
            //         backgroundPositionX[i + 1][j] + GetScreenWidth() - BACKGROUND_PIXEL_OFFSCREEN_OFFSET;
            // } 

            // when going right it goes left
            // if(backgroundPositionX[i][j] >= GetScreenWidth()) {

            //     backgroundPositionX[i][j] = 
            //         backgroundPositionX[i + 1][j] - GetScreenWidth();
            // }

            // ! #BUG One-pixels offsets

            // Move clouds (Moves Left)

            if(j == BACKGROUND_CLOUD_INDEX)
                totalMovement -= BACKGROUND_CLOUD_SPEED;
            

            // when going right, it goes left

            if(
                backgroundPositionX[i][j] > GetScreenWidth()
                && backgroundPositionX[i][j] + GetScreenWidth() > GetScreenWidth() * 2
                && totalMovement > 0.0f
            ) {


                backgroundPositionX[i][j] = 
                    backgroundPositionX[i + 1][j] - GetScreenWidth() + BACKGROUND_PIXEL_OFFSET;

            }

            // when going left, it goes right
            else if(
                backgroundPositionX[i][j] + GetScreenWidth() < 0.0f
                && backgroundPositionX[i][j] < -GetScreenWidth()
                && totalMovement < 0.0f
            ) {

                backgroundPositionX[i][j] = 
                    backgroundPositionX[i + 1][j] + GetScreenWidth() - BACKGROUND_PIXEL_OFFSET;
            };

            backgroundPositionX[i][j] += 
                std::roundf(totalMovement * (1 + j) * GetFrameTime() * PARLLEX_ACCELERATION);

            // if(i == indexParallexTarget[0][j]) {
                
            //     // backgroundPositionX[indexParallexTarget[0][j]][1] += cloudmovementcopy * BACKGROUND_CLOUD_SPEED * GetFrameTime();
            //     backgroundPositionX[indexParallexTarget[0][j]][j] += movementcopy * j * GetFrameTime() * PARLLEX_ACCELERATION;
            // }
            // else {

            //     if(
            //         backgroundPositionX[indexParallexTarget[1][j]][j] 
            //         < backgroundPositionX[indexParallexTarget[0][j]][j]
            //     ) {
            //         backgroundPositionX[indexParallexTarget[1][j]][j] = 
            //             backgroundPositionX[indexParallexTarget[0][j]][j] + GetScreenWidth();
            //     } else {

            //         backgroundPositionX[indexParallexTarget[1][j]][j] = 
            //             backgroundPositionX[indexParallexTarget[0][j]][j] - GetScreenWidth();
            //     }
            // }
        }
    }

}

void ParallexBackground::draw() {
    
    /*
    
        [0] 1. -> Sky
        [1] 2. -> clouds
        [2] 3. -> Mountain
        [3] 4. -> Grass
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

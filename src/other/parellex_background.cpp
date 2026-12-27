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

            // Move clouds (Moves Left)

            if(j == BACKGROUND_CLOUD_INDEX)
                totalMovement += BACKGROUND_CLOUD_SPEED;

            shouldBackgroundBeRepositioned(i, j, totalMovement);

            backgroundPositionX[i][j] += 
                totalMovement * (1.0f + j) * GetFrameTime() * PARLLEX_ACCELERATION;

            wrapBackground(i, j, totalMovement);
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

        drawBackground(backgroundPositionX[0][j - (int) ImageIndex::BACKGROUND_1], j);
        drawBackground(backgroundPositionX[1][j - (int) ImageIndex::BACKGROUND_1], j);
    }
}

void ParallexBackground::wrapBackground(const int i, const int j, const float totalMovementX) {

    /*
        Warning: Uses Brute Force POV: You defeated the bug that literally haunts you every day.
        Fixing this bug was like swimming in the ocean and finally free.
    */

    if(
        ((backgroundPositionX[i][j] - (backgroundPositionX[i + 1][j] + GetScreenWidth())) < 400.0f)
        && (backgroundPositionX[i][j] > (backgroundPositionX[i + 1][j] + GetScreenWidth()))
        && backgroundPositionX[i][j] != backgroundPositionX[i + 1][j] + GetScreenWidth()
        && backgroundPositionX[i][j] < GetScreenWidth()
        // && totalMovementX > 0.0f
    ) {

        std::cout << backgroundPositionX[i][j] - (backgroundPositionX[i + 1][j] + GetScreenWidth()) << "\n";

        backgroundPositionX[i][j] = (int) backgroundPositionX[i + 1][j] + GetScreenWidth();
        backgroundPositionX[i + 1][j] = (int) backgroundPositionX[i][j] - GetScreenWidth();
    }
}

void ParallexBackground::drawBackground(const float positionX, const int imageIndex) const {

    if(!((positionX > 0.0f && positionX < GetScreenWidth()) || (positionX + GetScreenWidth() > 0.0f)))
        return;

    DrawTexturePro(
        Textures::texture[(ImageIndex) imageIndex].texture,
        {
            0.0f, 0.0f,
            (float) Textures::texture[(ImageIndex) imageIndex].texture.width,
            (float) Textures::texture[(ImageIndex) imageIndex].texture.height,
        },
        {
            std::ceilf(positionX), 
            0.0f,
            (float) GetScreenWidth(),
            (float) GetScreenHeight(),
        }, 
        {0.0f, 0.0f}, 0.0f, WHITE
    );
}

void ParallexBackground::shouldBackgroundBeRepositioned(
    const int parallexIndex, const int backgroundIndex, 
    const float movement
) {

    // when going right, it goes left

    if(
        backgroundPositionX[parallexIndex][backgroundIndex] > GetScreenWidth()
        // I commented this line in-case this is needed one day. (27/12/26)
        // && backgroundPositionX[i][j] + GetScreenWidth() > GetScreenWidth() * 2
        && movement > 0.0f
    ) {

        backgroundPositionX[parallexIndex][backgroundIndex] = 
            backgroundPositionX[parallexIndex + 1][backgroundIndex] 
            - GetScreenWidth() + BACKGROUND_PIXEL_OFFSET;
    }

    // when going left, it goes right
    else if(
        backgroundPositionX[parallexIndex][backgroundIndex] + GetScreenWidth() < 0.0f
        && backgroundPositionX[parallexIndex][backgroundIndex] < -GetScreenWidth()
        && movement < 0.0f
    ) {

        backgroundPositionX[parallexIndex][backgroundIndex] = 
            backgroundPositionX[parallexIndex + 1][backgroundIndex] 
            + GetScreenWidth() - BACKGROUND_PIXEL_OFFSET;
    };
}

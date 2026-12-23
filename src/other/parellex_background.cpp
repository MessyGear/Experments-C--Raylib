#include "parellex_background.hpp"

// I'm soo tried

ParallexBackground::ParallexBackground() {

}

ParallexBackground::~ParallexBackground() {

}

void ParallexBackground::update(const Vector2 movement) {

}

void ParallexBackground::draw() {

    for(int i = 0; i < NUM_OF_PARLLEXES; i++) {

        for(int j = (int) ImageIndex::BACKGROUND_1; j < 1 + (int) ImageIndex::BACKGROUND_4; j++) {

            DrawTexturePro(
                Textures::texture[(ImageIndex) j].texture,
                {
                    0.0f, 0.0f,
                    (float) Textures::texture[(ImageIndex) j].texture.width,
                    (float) Textures::texture[(ImageIndex) j].texture.height,
                },
                {
                    backgroundPositionX[i][j - (int) ImageIndex::BACKGROUND_1], 
                    0.0f,
                    (float) GetScreenWidth(),
                    (float) GetScreenHeight(),
                }, 
                {0.0f, 0.0f}, 0.0f, WHITE
            );
        }
    }
}

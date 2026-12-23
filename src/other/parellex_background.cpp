#include "parellex_background.hpp"

// I'm soo tried

ParallexBackground::ParallexBackground() {

}

ParallexBackground::~ParallexBackground() {

}

void ParallexBackground::update() {

}

void ParallexBackground::draw() {

    for(Vector2 &backgroundPosition : backgroundPositions) {

        backgroundPosition.x -= 5.0f * GetFrameTime();

        for(int i = (int) ImageIndex::BACKGROUND_1; i < 1 + (int) ImageIndex::BACKGROUND_4; i++) {

            DrawTexturePro(
                Textures::texture[(ImageIndex) i].texture,
                {
                    0.0f, 0.0f,
                    (float) Textures::texture[(ImageIndex) i].texture.width,
                    (float) Textures::texture[(ImageIndex) i].texture.height,
                },
                {
                    backgroundPosition.x, 
                    backgroundPosition.y,
                    (float) GetScreenWidth(),
                    (float) GetScreenHeight(),
                }, 
                {0.0f, 0.0f}, 0.0f, WHITE
            );
        }
    }
}

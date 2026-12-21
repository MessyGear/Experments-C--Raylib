#include "graphic_elements.hpp"

GraphicElements::GraphicElements(): 
    graphicsEditor(*this)    
{

    shadowBoxes.push_back({500.0f, 500.0f, 100.0f, 100.0f});

    // We store the lights color in OpenGL Colors.

    lightSources.push_back(
        Utils::LightSource{

            {900.0f, 300.0f},
            {1.0, 0, 0}
        }
    );
}

GraphicElements::~GraphicElements() {

}

void GraphicElements::update() {

    graphicsEditor.update();
}

void GraphicElements::move(const Vector2 movement) {

    for(Rectangle &shadowBox : shadowBoxes) {

        shadowBox.x += movement.x * GetFrameTime();
        shadowBox.y += movement.y * GetFrameTime();
    }

    for(Utils::LightSource &lightSource : lightSources) {

        lightSource.position.x += movement.x * GetFrameTime();
        lightSource.position.y += movement.y * GetFrameTime();
    }
}

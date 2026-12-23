#include "graphic_elements.hpp"

GraphicElements::GraphicElements() {\
    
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

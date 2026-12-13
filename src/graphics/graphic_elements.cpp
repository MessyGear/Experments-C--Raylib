#include "graphic_elements.hpp"

GraphicElements::GraphicElements() {

    shadowBoxes.push_back({100.0f, 100.0f, 100.0f, 100.0f});

    lightSources.push_back(
        Utils::LightSource{

            {100.0f, 100.0f},
            {255, 0, 0, 255}
        }
    );
}

GraphicElements::~GraphicElements() {

}

void GraphicElements::update() {

}

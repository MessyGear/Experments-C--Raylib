#include "graphics_editor.hpp"

GraphicsEditor::GraphicsEditor(
    std::vector<Rectangle> &shadowBoxes, 
    std::vector<Utils::LightSource> &lightSources
): 
    shadowBoxes(shadowBoxes), lightSources(lightSources)   
{

}

GraphicsEditor::~GraphicsEditor() {

}

void GraphicsEditor::update() {

    if(Global::addLightSource) {

        lightSources.push_back({{0, 0}, {1.0f, 0.0f, 0.0f}});
        Global::selectedLightSource_p = &lightSources[lightSources.size() - 1];

        Global::addLightSource = false;

    } else if(Global::addShadowBox) {

        shadowBoxes.push_back({0, 0, 100, 100});
        Global::selectedShadowBox_p = &shadowBoxes[shadowBoxes.size() - 1];

        Global::addShadowBox = false;
    }
}

#include "graphics_editor.hpp"

GraphicsEditor::GraphicsEditor(GraphicElements &graphicElements): 
    graphicElements(graphicElements)    
{

}

GraphicsEditor::~GraphicsEditor() {

}

void GraphicsEditor::update() {

    if(Global::addLightSource) {

        graphicElements.lightSources.push_back({{0, 0}, {1.0f, 0.0f, 0.0f}});
        Global::selectedLightSource_p = &graphicElements.lightSources[graphicElements.lightSources.size()];
    } else if(Global::addShadowBox) {

        graphicElements.shadowBoxes.push_back({0, 0, 100, 100});
        Global::selectedShadowBox_p = &graphicElements.shadowBoxes[graphicElements.shadowBoxes.size()];
    }
}

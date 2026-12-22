#include "vars.hpp"

FPSTYPE Global::fpsType = FPSTYPE::SIXTY_FPS;
int Global::selectedtileTypeIndex = 0;
const Color Global::testColor = {255, 0, 0, 100};
float Global::deltaTimeIt = 0.0f;
bool Global::hackerMode = false;
int Global::shaderIndex = 8;

Rectangle Global::THE_DEBUG_RECT = {0, 0, 0, 0};
Vector2 Global::THE_DEBUG_VECTOR = {0, 0};

bool Global::writeData = false;
bool Global::readData = false;

GraphicElementsType Global::graphicElementsTypeSelected = GraphicElementsType::SHADOW_BOXES;
Utils::LightSource *Global::selectedLightSource_p = nullptr;
Rectangle *Global::selectedShadowBox_p = nullptr;

bool Global::addLightSource = false;
bool Global::addShadowBox = false;


bool Global::showAllLightSourcesDebug = false;
bool Global::showAllShadowBoxesDebug = false;

bool Global::deleteSelectedGraphicElement = false;
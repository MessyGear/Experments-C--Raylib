#include "vars.hpp"

FPSTYPE Global::fpsType = FPSTYPE::SIXTY_FPS;
int Global::selectedtileTypeIndex = 0;
const Color Global::testColor = {255, 0, 0, 100};
float Global::deltaTimeIt = 0.0f;
bool Global::hackerMode = true;
int Global::shaderIndex = 7;

Rectangle Global::THE_DEBUG_RECT = {0, 0, 0, 0};
Vector2 Global::THE_DEBUG_VECTOR = {0, 0};
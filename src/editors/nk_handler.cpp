#include "nk_handler.hpp"

NKHandler::~NKHandler() {

    UnloadNuklear(nk);
}

void NKHandler::draw() {

    DrawNuklear(nk);
}

void NKHandler::update() {

    UpdateNuklear(nk);

    nk_begin(
        nk, "Utils", 
        nk_rect(100, 100, 420, 720), 
        NK_WINDOW_BORDER|NK_WINDOW_MOVABLE|NK_WINDOW_CLOSABLE
    );
    {   
        updateElements();
    }
    nk_end(nk);
}

void NKHandler::updateElements() {

    nk_layout_row_static(nk, 50, 150, 1);

    const char *fpsTypes[] = {

        GET_VAR_NAME(THIRTY_FPS),
        GET_VAR_NAME(SIXTY_FPS),
        GET_VAR_NAME(HUNDRED_AND_TWENTY_FPS),
        GET_VAR_NAME(MAXFPS),
    };

    nk_label(nk, ("FPS: " + Utils::toString(GetFPS())).c_str(), NK_TEXT_CENTERED);

    Global::addLightSource = nk_button_label(nk, "Add LightSource");
    Global::addShadowBox = nk_button_label(nk, "Add ShadowBoxes");

    int temp = (int) Global::fpsType;
    
    nk_combobox(nk, fpsTypes, 4, &temp, 20, {100, 100});

    if(Global::selectedLightSource_p) {
        
        nk_label(
            nk, 
            ("X: " + Utils::toString(Global::selectedLightSource_p->position.x)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedLightSource_p->position.x = nk_slide_float(
            nk, 0.0f, Global::selectedLightSource_p->position.x, 
            (float) GetScreenWidth(), 1.0f
        );

        nk_label(
            nk, 
            ("Y: " + Utils::toString(Global::selectedLightSource_p->position.y)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedLightSource_p->position.y = nk_slide_float(
            nk, 0.0f, Global::selectedLightSource_p->position.y, 
            (float) GetScreenHeight(), 1.0f
        );

        nk_colorf customColor = {

            Global::selectedLightSource_p->color.r,
            Global::selectedLightSource_p->color.g,
            Global::selectedLightSource_p->color.b,
            1.0f
        };

        nk_colorf newCustomColor = nk_color_picker(nk, customColor, NK_RGB);

        Global::selectedLightSource_p->color = {

            newCustomColor.r,
            newCustomColor.g,
            newCustomColor.b,
        };

        Global::deleteSelectedGraphicElement = nk_button_label(nk, "Delete LightSource");

    } else if(Global::selectedShadowBox_p) {

        nk_label(
            nk, 
            ("X: " + Utils::toString(Global::selectedShadowBox_p->x)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedShadowBox_p->x = nk_slide_float(
            nk, 0.0f, Global::selectedShadowBox_p->x, 
            (float) GetScreenWidth(), 1.0f
        );

        nk_label(
            nk, 
            ("Y: " + Utils::toString(Global::selectedShadowBox_p->y)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedShadowBox_p->y = nk_slide_float(
            nk, 0.0f, Global::selectedShadowBox_p->y, 
            (float) GetScreenHeight(), 1.0f
        );

        nk_label(
            nk, 
            ("Width: " + Utils::toString(Global::selectedShadowBox_p->width)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedShadowBox_p->width = nk_slide_float(
            nk, 0.0f, Global::selectedShadowBox_p->width, 
            (float) 1000, 1.0f
        );

        nk_label(
            nk, 
            ("Height: " + Utils::toString(Global::selectedShadowBox_p->height)).c_str(), 
            NK_TEXT_CENTERED
        );

        Global::selectedShadowBox_p->height = nk_slide_float(
            nk, 0.0f, Global::selectedShadowBox_p->height, 
            (float) 1000, 1.0f
        );

        Global::deleteSelectedGraphicElement = nk_button_label(nk, "Delete ShadowBox");
    }
    
    if(nk_button_label(nk, "Uncase Elements")) {

        Global::selectedLightSource_p = nullptr;
        Global::selectedShadowBox_p = nullptr;
    };

    nk_checkbox_label(nk, "Debug ShadowBoxes", &Global::showAllShadowBoxesDebug);
    nk_checkbox_label(nk, "Debug LightSources", &Global::showAllLightSourcesDebug);

    if(Global::fpsType != (FPSTYPE) temp) {
        
        Global::fpsType = (FPSTYPE) temp;

        switch(Global::fpsType) {

            case FPSTYPE::THIRTY_FPS:

                SetTargetFPS(30);
                break;

            case FPSTYPE::SIXTY_FPS:
            
                SetTargetFPS(60);
                break;

            case FPSTYPE::HUNDRED_AND_TWENTY_FPS:
            
                SetTargetFPS(120);
                break;

            case FPSTYPE::MAXFPS:
            
                SetTargetFPS(0);
                break;
        }
    }

    nk_label(nk, "RECT", NK_TEXT_LEFT);
    Global::THE_DEBUG_RECT.x = nk_slide_float(nk, -400, Global::THE_DEBUG_RECT.x, 400.0f, 1.0f);
    Global::THE_DEBUG_RECT.y = nk_slide_float(nk, -400, Global::THE_DEBUG_RECT.y, 400.0f, 1.0f);
    Global::THE_DEBUG_RECT.width = nk_slide_float(nk, -400, Global::THE_DEBUG_RECT.width, 400.0f, 1.0f);
    Global::THE_DEBUG_RECT.height = nk_slide_float(nk, 0, Global::THE_DEBUG_RECT.height, 400.0f, 1.0f);

    nk_label(nk, "VECTOR", NK_TEXT_LEFT);
    Global::THE_DEBUG_VECTOR.x = nk_slide_float(nk, -400, Global::THE_DEBUG_VECTOR.x, 400.0f, 1.0f);
    Global::THE_DEBUG_VECTOR.y = nk_slide_float(nk, -400, Global::THE_DEBUG_VECTOR.y, 400.0f, 1.0f);

    const char *tileItems[] = {"WALL", "CLOCK", "COUCH", "STAND"};

    nk_label(nk, "TileType", NK_TEXT_LEFT);
    Global::selectedtileTypeIndex = nk_slide_int(nk, 0, Global::selectedtileTypeIndex, Global::tileSrcPositions.size(), 1);

    nk_label(nk, "Shaders", NK_TEXT_LEFT);
    Global::shaderIndex = nk_slide_int(nk, 0, Global::shaderIndex, 9, 1);

    // Hacker mode, enables for player to go flying

    nk_checkbox_label(nk, "Hacker Mode", &Global::hackerMode);
    nk_checkbox_label(nk, "Write Data", &Global::writeData);
    nk_checkbox_label(nk, "Read Data", &Global::readData);
}

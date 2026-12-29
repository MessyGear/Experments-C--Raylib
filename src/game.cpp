#include "game.hpp"

Game::Game() {

    SetExitKey(KEY_NULL);

    Global::setData();
    data.readData(DataMapIndex::DEV_MAP);
}
 
// I should be revising than doing coding. LOL

Game::~Game() {

    
}

void Game::handleUpdating() {

    BeginDrawing();
    {
        ClearBackground(BLACK);

        updateGame();
        applyGraphics();


#if ENABLE_RENDERDOC

        if(RendererDebugger::isRenderDocFrameCapturing())
            RendererDebugger::endRenderDocCapture();

#endif
        nkHandler.draw();
    }   
    EndDrawing();
}

void Game::gameLoop() {

    while(!WindowShouldClose()) {

        nkHandler.update();
        handleUpdating();
    }

    CloseWindow();
}

void Game::updateGame() {

    parallexBackground.update(player.getCameraMovement().x);
    world.update(player.getCameraMovement());

    player.update();
    
    button.active = button.getState(UI::Button_State::MOUSE_HOVER);

    button.update(Global::THE_DEBUG_VECTOR);

#ifdef DEBUG_ENABLED

    data.update();

#endif

    // world.setpickedTile((TileType) Utils::selectedtileTypeIndex);
    // data.writeData(DataMapIndex::DEV_MAP);
}

void Game::drawGame() {

    world.draw();
    player.draw();

    UI::drawBases({Global::THE_DEBUG_RECT.x, Global::THE_DEBUG_RECT.y}, {6, 3});
    button.draw();
}

void Game::applyGraphics() {    

    // Hot-code reload shaders

#ifdef DEBUG_ENABLED

    if(IsKeyPressed(KEY_L)) {

        Terminal::clear();
        Shaders::compileShaders();
    }
#endif

    // This func is not drawing, it works but now shows a Black screen
    parallexBackground.draw();

    renderer.beginTargetRender();
    {
        ClearBackground(BLACK);
        
    //     // DrawTextureV(classicImage, {600, 500}, WHITE);
        particleManager.draw();
    }
    renderer.endTargetRender();
    
    renderer.setCurrentShader((ShaderIndex) Global::shaderIndex);
    renderer.applyShader({player.getObject().x, GetScreenHeight() - player.getObject().y});

    renderer.beginTargetRender();
    {

        renderer.drawResult();
    }
    renderer.endTargetRender();

    renderer.setCurrentShader(ShaderIndex::REMOVE_BLACK);
    renderer.applyShader({});

    renderer.drawResult();

    drawGame();


#ifdef DEBUG_ENABLED

    renderer.drawDebugExternal();
#endif
}

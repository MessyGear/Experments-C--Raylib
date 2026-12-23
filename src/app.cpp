#include "App.hpp"

#ifdef DEBUG_ENABLED

#define RAYLIB_NUKLEAR_IMPLEMENTATION
#include "raylib-nuklear.h"

#endif

// I love Programing! Yeah 

void App::launch() {

#ifdef DEBUG_ENABLED

    Benchmark::start("App Start Time");

    _setup();

    Benchmark::stop();
#else

    _setup();

#endif


    Game game;
    game.run();
}

void App::_setup() {

// NEVER use const chars *. those can create bad excepts.

#if ENABLE_RENDERDOC

    RendererDebugger::loadRenderDoc();

#endif


// Don't spell it wrong Opps!

#ifndef DEBUG_ENABLED

    SetTraceLogLevel(LOG_NONE);
#endif

    static_assert(RAYLIB_VERSION_MAJOR > 3);

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 800, "Unamed Game");
    Image favicon = LoadImage("../assets/icon/favicon.png");

    // Sometimes it doesn't work don't know why?
    SetWindowIcon(favicon); 
    
    SetWindowState(FLAG_WINDOW_MAXIMIZED);
    
    SetTargetFPS(60);
    InitAudioDevice();
    
    AssetsLoader::load();
    UI::init();

    UnloadImage(favicon);
}


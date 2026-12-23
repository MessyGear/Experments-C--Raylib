#pragma once
#include <raylib.h>
#include <iostream>
#include "game.hpp"
#include "utility/assets.hpp"
#include "ui/ui.hpp"
#include "graphics/renderer.hpp"
#include "utility/benchmark.hpp"


// Using ENG-US for stuff
// Use snake_case for files and camelCase for general stuff

namespace App {

    void launch();
    void _setup();
}
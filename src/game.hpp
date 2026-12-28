#pragma once
#include <iostream>
#include <cstddef>
#include <memory>
#include <raylib.h>
#include "entities/sprite.hpp"
#include "entities/player.hpp"
#include "utility/assets.hpp"
#include "utility/data.hpp"
#include "managers/world.hpp"
#include "editors/nk_handler.hpp"
#include "graphics/renderer.hpp"
#include "other/parellex_background.hpp"
#include "ui/ui.hpp"
#include "global/data_maps.hpp"

class Game {

    public:

        Game();
        ~Game();

        void run() { gameLoop(); };

    private:

        Color backgroundColor = {100, 100, 100, 155};
        
        Renderer renderer;

        ParallexBackground parallexBackground;

        World world = World(renderer.giveGraphicElements_r());
        Player player = Player({500, 300, 100, 100}, world.giveTiles_r());
        UI::Button button;

        ParticleManager &particleManager = world.giveParticleManager_r();

        Data data = Data(
            world.giveTiles_r(), 
            player.getObject_r(), 
            world.getWorldPos_r(),
            renderer.giveGraphicElements_r().shadowBoxes,
            renderer.giveGraphicElements_r().lightSources
        );

        Texture2D classicImage = LoadTexture("../assets/example/circle.png");

        void handleUpdating();

        void gameLoop();

        void updateGame();
        void drawGame();

        void applyGraphics();

        NKHandler nkHandler;

};
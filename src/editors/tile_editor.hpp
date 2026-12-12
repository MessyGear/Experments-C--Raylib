#pragma once
#include <raylib.h>
#include <vector>
#include "../entity_classes/tile.hpp"
#include "../utility/assets.hpp"
#include "../utility/utils.hpp"

class TileEditor {

    public:

        TileEditor(std::vector<Tile> &tiles);
        ~TileEditor();

        void update(const Vector2 worldPos);

    private:

        const Vector2 tileSize = Textures::texture[ImageIndex::TILE].GetFrameSize();
        Vector2 tempWorldVec;
        Rectangle tilePlacerRect;

        TileType pickedTile = TileType::GRASS_BOTTOM_LEFT_BLOCK;

        std::vector<Tile> &tiles;
};
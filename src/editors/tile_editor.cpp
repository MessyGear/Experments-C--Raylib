#include "tile_editor.hpp"

TileEditor::TileEditor(std::vector<Tile> &tiles):
    tiles(tiles)
{

}

TileEditor::~TileEditor() {

}

void TileEditor::update(const Vector2 worldPos) {

    if(IsKeyPressed(KEY_T))
        enable = !enable;

    if(!enable)
        return;

    if((!Utils::isSameXorY(GetMouseDelta(), {0, 0})) || !Utils::isSameXorY(worldPos, tempWorldVec)) {

        tempWorldVec = worldPos;

        for(float x = 0; x < tileSize.x * WORLD_SIZE; x += tileSize.x) {
            for(float y = 0; y < tileSize.y * WORLD_SIZE; y += tileSize.y) {

                if(CheckCollisionPointRec(
                    GetMousePosition(), 
                    {x + worldPos.x, y + worldPos.y, tileSize.x, tileSize.y}
                )) {
                    tilePlacerRect = {x + worldPos.x, y + worldPos.y, tileSize.x, tileSize.y};
                    break;
                }
            }
        }
    }

    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {

        TileType selectedType = static_cast<TileType>(Global::selectedtileTypeIndex);

        for(auto &tile : tiles) {

            if(CheckCollisionPointRec(GetMousePosition(), tile.getObject()) && selectedType == tile.getType())
                return;
        }

        tiles.push_back(Tile({tilePlacerRect.x, tilePlacerRect.y}, selectedType));
    } else if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {

        for(auto it = tiles.begin(); it < tiles.end(); it++) {

            if(CheckCollisionPointRec(GetMousePosition(), it->getObject())) {
                it = tiles.erase(it);
                return;
            }
        }
    } else if(IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE) || IsKeyPressed(KEY_P)) {

        // For those who use a laptop.

        for(auto &tile : tiles) {

            if(CheckCollisionPointRec(GetMousePosition(), tile.getObject())) {

                Global::selectedtileTypeIndex = static_cast<int>(tile.getType());
                return;
            }
        }
    }

    Utils::debugRect(tilePlacerRect);
}

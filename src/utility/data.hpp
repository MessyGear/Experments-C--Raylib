#pragma once
#include <raylib.h>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include <math.h>
#include <map>
#include <string>
#include "../entities/tile.hpp"
#include "../utility/utils.hpp"
#include "../utility/util_structs.hpp"

// Using thirdparty lib called json for data, README: [https://github.com/nlohmann/json]

using Json = nlohmann::json;

enum class DataMapIndex {

    DEV_MAP = -1,
    MAP_1 = 0,
    MAP_2,
};

class Data {

    public:

        Data(
            std::vector<Tile> &tiles, 
            Rectangle &playerObject, 
            Vector2 &worldPos,
            std::vector<Rectangle> &shadowBoxes,
            std::vector<Utils::LightSource> &lightSources
        );

        void writeData(DataMapIndex mapIndex);

        
        void readData(DataMapIndex mapIndex);
        
        // call in debug
        
#ifdef DEBUG_ENABLED
        
        void update();
#endif
        
    private:

        // Remove the J in Json, it is spoolilious.

        Json data;

        std::vector<Tile> &tiles;
        Rectangle &playerObject;
        Vector2 &worldPos;

        std::vector<Rectangle> &shadowBoxes;
        std::vector<Utils::LightSource> &lightSources;

        std::map<DataMapIndex, std::string> dataMap;
};
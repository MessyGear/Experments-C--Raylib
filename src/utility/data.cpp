#include "data.hpp"

Data::Data(
    std::vector<Tile> &tiles, 
    Rectangle &playerObject, 
    Vector2 &worldPos,
    std::vector<Rectangle> &shadowBoxes,
    std::vector<Utils::LightSource> &lightSources
): 
    tiles(tiles), playerObject(playerObject), worldPos(worldPos), 
    shadowBoxes(shadowBoxes), lightSources(lightSources)    
{

    // Using camelCase for json files, please do not mess it up

    dataMap[DataMapIndex::DEV_MAP] = "devMap";
    dataMap[DataMapIndex::MAP_1] = "map1";
    dataMap[DataMapIndex::MAP_2] = "map1";

}

void Data::writeData(DataMapIndex mapIndex) {

    const std::string mapName = dataMap[mapIndex];

    // clear already-there data, so no repetition!

    if(data.size() != 0)
        data.clear();

    data[mapName]["playerPos"] = {

        {"x", std::floorf(playerObject.x)},
        {"y", std::floorf(playerObject.y)}
    };

    data[mapName]["worldPos"] = {

        {"x", std::floorf(worldPos.x)},
        {"y", std::floorf(worldPos.y)}
    };

    for(const auto tile : tiles) {

        Rectangle tileObject = tile.getObject();

        data[mapName]["tiles"].push_back(
            {
                {
                    "position", {
                        {"x", std::floorf(tileObject.x)}, 
                        {"y", std::floorf(tileObject.y)}
                    },
                },
                {
                    "type", tile.getType()
                }
            }
        );
    }

    for(const auto shadowBox : shadowBoxes) {

        data[mapName]["shadowBoxes"].push_back(
            {
                {"x", std::floorf(shadowBox.x)}, 
                {"y", std::floorf(shadowBox.y)}, 
                {"width", std::floorf(shadowBox.width)}, 
                {"height", std::floorf(shadowBox.height)}, 
            }
        );
    }

    for(const auto lightSource : lightSources) {

        data[mapName]["lightSources"].push_back(
            {
                {
                    "position", {

                        {"x", std::floorf(lightSource.position.x)}, 
                        {"y", std::floorf(lightSource.position.y)}
                    }
                },
                {
                    "color", {

                        {"r", lightSource.color.r},
                        {"b", lightSource.color.b},
                        {"g", lightSource.color.g}
                    }
                }
            }
        );
    }

    std::ofstream file(DATA_PATH);

    file << data.dump(JSON_INDENT);

    file.close();
}

void Data::readData(DataMapIndex mapIndex) {

    if(tiles.size() != 0)
        tiles.clear();
    
    if(shadowBoxes.size() != 0)
        shadowBoxes.clear();

    if(lightSources.size() != 0)
        lightSources.clear();

    const std::string mapName = dataMap[mapIndex];

    std::ifstream file(DATA_PATH);

    // Make sure you don't modify the var data when reading

    Json data = Json::parse(file);

    playerObject.x = data[mapName]["playerPos"]["x"];
    playerObject.y = data[mapName]["playerPos"]["y"];

    worldPos = {data[mapName]["worldPos"]["x"], data[mapName]["worldPos"]["y"]}; 

    // Notch's post are kinda sad, he is getting a bit lost.

    for(Json::iterator it = data[mapName]["tiles"].begin(); it != data[mapName]["tiles"].end(); it++) {

        const Json tiledata = *it;

        tiles.push_back(
            Tile(
                {tiledata["position"]["x"], tiledata["position"]["y"]},
                tiledata["type"]
            )
        );
    }

    for(
        Json::iterator it = data[mapName]["lightSources"].begin(); 
        it != data[mapName]["lightSources"].end();
        it++
    ) {

        const Json lightSourceData = *it;

        lightSources.push_back(
            {
                {lightSourceData["position"]["x"], lightSourceData["position"]["y"]},
                {lightSourceData["color"]["r"], lightSourceData["color"]["g"], lightSourceData["color"]["b"]}
            }
        );
    }

    for(
        Json::iterator it = data[mapName]["shadowBoxes"].begin(); 
        it != data[mapName]["shadowBoxes"].end();
        it++
    ) {

        const Json shadowBoxData = *it;

        shadowBoxes.push_back(
            {
                shadowBoxData["x"], shadowBoxData["y"],
                shadowBoxData["width"], shadowBoxData["height"]
            }
        );
    }
}

#ifdef DEBUG_ENABLED

void Data::update() {

    if(Global::readData) {
        readData(DataMapIndex::DEV_MAP);
        Global::readData = false;
    }

    if(Global::writeData) {
        writeData(DataMapIndex::DEV_MAP);
        Global::writeData = false;
    }
}
#endif

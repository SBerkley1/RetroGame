#ifndef LEVEL_CLASS_H
#define LEVEL_CLASS_H

#include "Environment.h"
#include "Tile.h"
#include "DoorDefinition.h"
#include "DoorInteractionResult.h"
#include "ItemPickup.h"

#include "raylib.h"

#include <string>
#include <vector>

class Level {
public:
    Level(Environment environment, const std::string &name, int levelNumber
        , const std::vector<std::string> &tilemap, Vector2 spawnPosition
        , int tileSize, const std::vector<DoorDefinition> &doors = {}
        , const std::vector<ItemPickup> &itemPickups = {});

    Environment getEnvironment() const;
    const std::string& getName() const;
    const std::vector<std::vector<Tile>>& getTileMap() const;
    Vector2 getSpawnPosition() const;
    int getLevelNumber() const;
    const std::vector<Rectangle>& getCollisions() const;
    const std::vector<ItemPickup>& getItemPickups() const;

    bool OpenDoor(int row, int column);
    bool RemoveItemPickup(int index);

    int CheckItemPickup(const Rectangle& playerBounds) const;

    DoorInteractionResult OpenDoorInArea(const Rectangle &area, bool hasKey);

    void Draw(int tileSize) const;

private:
    void GenerateCollisions();

    Environment environment;
    std::string name;
    int levelNumber;
    std::vector<std::vector<Tile>> tilemap;
    Vector2 spawnPosition;
    std::vector<Rectangle> collisions;
    int tileSize;
    std::vector<ItemPickup> itemPickups;
};


#endif // LEVEL_CLASS_H
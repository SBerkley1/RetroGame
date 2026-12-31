#include "Level.h"
#include "TileProperties.h"
#include <stdexcept>


Color GetTileColor(TileType tileType)
{
    switch (tileType) {
        case TileType::empty:
            return BLANK;

        case TileType::wall:
            return GRAY;

        case TileType::grass:
            return DARKGREEN;

        case TileType::water:
            return DARKBLUE;

        case TileType::door:
            return DARKBROWN;

        default:
            throw std::logic_error("Unknown tile type");
    }
}

TileType ConvertCharacterToTile(char character)
{
    switch (character) {
        case ' ':
            return TileType::empty;

        case '#':
            return TileType::wall;

        case '.':
            return TileType::grass;

        case '~':
            return TileType::water;

        case 'D':
            return TileType::door;

        default:
            throw std::invalid_argument("Invalid Tile character");
    }
}

std::vector<std::vector<Tile>> ConvertTilemap(const std::vector<std::string>& characterMap)
{
    if (characterMap.empty()) {
        throw std::invalid_argument("Character map cannot be empty");
    }
    // create an empty tileMap to populate and return
    std::vector<std::vector<Tile>> tileMap{};

    const int rows = characterMap.size();
    const int cols = characterMap[0].size();

    for (int i = 0; i < rows; ++i) {
        // checking that the map is the correct size before proceeding
        if (characterMap[i].size() != characterMap[0].size()) {
            throw std::invalid_argument("Inconsistent map row length");
        }

        std::vector<Tile> tileRow;

        for (int j = 0; j < cols; ++j) {
            tileRow.push_back({ ConvertCharacterToTile(characterMap[i][j]), DoorState::locked });
        }

        tileMap.push_back(std::move(tileRow));
    }

    return tileMap;
}



Level::Level(Environment environment, const std::string &name, int levelNumber
            , const std::vector<std::string> &tilemap, Vector2 spawnPosition
            , int tileSize, const std::vector<DoorDefinition> &doors
            , const std::vector<ItemPickup> &itemPickups)
    : environment {environment}, name {name}, levelNumber {levelNumber}
    , tilemap {ConvertTilemap(tilemap)}, spawnPosition {spawnPosition}, tileSize {tileSize}
    , itemPickups {itemPickups}
{
    for (const DoorDefinition& door : doors) {
    if (door.row < 0 || door.row >= tilemap.size()) {
        throw std::out_of_range("Door row is outside the tilemap.");
    }

    if (door.column < 0 || door.column >= tilemap[door.row].size()) {
        throw std::out_of_range("Door column is outside the tilemap.");
    }

    Tile& tile = this->tilemap[door.row][door.column];

    if (tile.type != TileType::door) {
        throw std::invalid_argument("Door definition does not point to a door tile.");
    }

    tile.doorState = door.state;
}

    GenerateCollisions();
}

Environment Level::getEnvironment() const
{
    return this->environment;
}

const std::string &Level::getName() const
{
    return this->name;
}

const std::vector<std::vector<Tile>>& Level::getTileMap() const
{
    return this->tilemap;
}

Vector2 Level::getSpawnPosition() const
{
    return this->spawnPosition;
}

int Level::getLevelNumber() const
{
    return this->levelNumber;
}

const std::vector<Rectangle> &Level::getCollisions() const
{
    return this->collisions;
}

const std::vector<ItemPickup> &Level::getItemPickups() const
{
    return this->itemPickups;
}

bool Level::OpenDoor(int row, int column)
{
    if (row < 0 || row >= tilemap.size()) {
        return false;
    }

    if (column < 0 || column >= tilemap[row].size()) {
        return false;
    }

    Tile& tile = tilemap[row][column];
    if (tile.type != TileType::door || tile.doorState == DoorState::open) {
        return false;
    }

    // open tile and regenerate collisions 
    tile.doorState = DoorState::open;
    GenerateCollisions();

    return true;
}

bool Level::RemoveItemPickup(int index)
{
    if (index < 0 || index >= itemPickups.size()) {
        return false;
    }

    itemPickups.erase(itemPickups.begin() + index);

    return true;
}

int Level::CheckItemPickup(const Rectangle &playerBounds) const
{
    for (int i = 0; i < itemPickups.size(); ++i) {
        Rectangle pickupBounds {
            itemPickups[i].position.x - 10,
            itemPickups[i].position.y - 10,
            20,
            20
        };

        if (CheckCollisionRecs(playerBounds, pickupBounds)) {
            return i;
        }
    }

    return -1;
}

DoorInteractionResult Level::OpenDoorInArea(const Rectangle &area, bool hasKey)
{
    for (int row = 0; row < tilemap.size(); ++row) {
        for (int col = 0; col < tilemap[row].size(); ++col) {
            Tile& tile = tilemap[row][col];

            if (tile.type != TileType::door || tile.doorState == DoorState::open) {
                continue;
            }

            Rectangle doorBounds {
                static_cast<float>(col * tileSize),
                static_cast<float>(row * tileSize),
                static_cast<float>(tileSize),
                static_cast<float>(tileSize)
            };

            // check whether the player's interaction area overlaps a door
            if (CheckCollisionRecs(area, doorBounds)) {
                if (tile.doorState == DoorState::closed) {
                    tile.doorState = DoorState::open;
                    GenerateCollisions(); // regenerate collision with new state
                    return DoorInteractionResult::doorOpened;
                }

                if (tile.doorState == DoorState::locked) {
                    if (hasKey) {     
                        tile.doorState = DoorState::open;
                        GenerateCollisions(); // regenerate collision with new state
                        return DoorInteractionResult::lockedDoorOpened;
                    }
                    else {
                        return DoorInteractionResult::lockedDoorNeedsKey;
                    }
                }
            }
        }
    }

    return DoorInteractionResult::noDoorFound;
}

void Level::Draw(int tileSize) const
{
    const int rows = tilemap.size();

    for (int i= 0; i < rows; ++i) {
        for (int j= 0; j < tilemap[i].size(); ++j) {
            const Tile& tile = tilemap[i][j];

            if (tile.type == TileType::empty) {
                continue;
            }

            TileProperties properties = GetTileProperties(tile.type);
            Color color = properties.color;

            if (tile.type == TileType::door) {
                switch (tile.doorState) {
                    case DoorState::closed:
                        color = DARKBROWN;
                        break;

                    case DoorState::locked:
                        color = RED;
                        break;

                    case DoorState::open:
                        color = RAYWHITE;
                        break;
                    
                    default:
                        throw std::runtime_error("Invalid DoorState.");
                }
            }

            DrawRectangle(
                j * tileSize,
                i * tileSize,
                tileSize,
                tileSize,
                color
            );
        }
    }

    // draw ItemType::key
    for (const ItemPickup& pickup : itemPickups) {
        switch (pickup.type) {
            // simple drawing of a key using a circle and rectangle
            case ItemType::key:    
                DrawCircle(
                    static_cast<int>(pickup.position.x),
                    static_cast<int>(pickup.position.y),
                    8,
                    GOLD
                );

                DrawRectangle(
                    static_cast<int>(pickup.position.x),
                    static_cast<int>(pickup.position.y - 2),
                    20,
                    4,
                    GOLD
                );
                break;
            // draw potion bottle
            case ItemType::potion:
               
                DrawRectangle(
                    static_cast<int>(pickup.position.x - 10),
                    static_cast<int>(pickup.position.y - 10),
                    20,
                    20,
                    PURPLE
                );

                DrawRectangle(
                    static_cast<int>(pickup.position.x - 6),
                    static_cast<int>(pickup.position.y - 16),
                    12,
                    6,
                    GRAY
                );
                break;
                // draw a frog
                case ItemType::frog:
                    // frog body
                    DrawRectangle(
                        static_cast<int>(pickup.position.x - 10),
                        static_cast<int>(pickup.position.y - 5),
                        20,
                        12,
                        GREEN
                    );
                    // frog eyes
                    DrawCircle(
                        static_cast<int>(pickup.position.x - 6),
                        static_cast<int>(pickup.position.y - 7),
                        4,
                        LIME
                    );
                    DrawCircle(
                        static_cast<int>(pickup.position.x + 6),
                        static_cast<int>(pickup.position.y - 7),
                        4,
                        LIME
                    );
                    // frog feet
                    DrawRectangle(
                        static_cast<int>(pickup.position.x - 12),
                        static_cast<int>(pickup.position.y + 5),
                        6,
                        4,
                        GREEN
                    );
                    DrawRectangle(
                        static_cast<int>(pickup.position.x + 6),
                        static_cast<int>(pickup.position.y + 5),
                        6,
                        4,
                        GREEN
                    );
                    break;
            
            default:
                break;
        }
    }
}

void Level::GenerateCollisions()
{
    // clear any previous collisions in order to update collisions
    collisions.clear();

    const int rows = tilemap.size();

    for (int i= 0; i < rows; ++i) {
        for (int j= 0; j < tilemap[i].size(); ++j) {
            // retrieve tile's property to see if movement is blocked
            const Tile& tile = tilemap[i][j];
            TileProperties properties = GetTileProperties(tile.type);
            if (properties.blocksMovement && 
                !(tile.type == TileType::door && tile.doorState == DoorState::open)) {

                float x = j * tileSize;
                float y = i * tileSize;

                collisions.push_back(
                    Rectangle{ x, y, static_cast<float>(tileSize), static_cast<float>(tileSize) }
                );
            }
        }
    }    
}

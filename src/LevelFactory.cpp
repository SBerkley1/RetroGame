#include <stdexcept>

#include "LevelFactory.h"
#include "Level.h"

LevelFactory::LevelFactory(int tileSize)
{   
    // dungeons 
    levels.emplace(Environment::dungeon, std::vector<Level> {
        Level {
            Environment::dungeon,
            "Dungeon - Room 1",
            1,
            {
                "################",
                "#              #",
                "#   ##         #",
                "#   ##         D",
                "#              #",
                "#              #",
                "#      .....   #",
                "#      .....   #",
                "################"
                },
                {100.0f, 300.0f},
                tileSize,
                {
                    // set door to a locked door { row, column, DoorState }
                    // row and column are vector index numbers
                    { 3, 15, DoorState::locked}
                },
                {
                    // set locations of ItemType(s)
                    { ItemType::key, { 375.0f, 325.0f} },
                    { ItemType::potion, { 275.0f, 325.0f} }
                }
            },
        
        Level {
                Environment::dungeon,
                "Dungeon - Room 2",
                2,
                {
                    "################",
                    "#..............#",
                    "#..............#",
                    "D..............#",
                    "#..............#",
                    "#.........##...#",
                    "#.........##...#",
                    "#..............#",
                    "################"
                },
                {75.0f, 250.0f},
                tileSize,
                {
                    // setting the door to closed door for test
                    { 3, 0, DoorState::closed }
                }
        }
    });
    

    // Open Plains
    levels.emplace(Environment::openPlain, std::vector<Level> {
        Level {
            Environment::openPlain,
            "Open Plains - Screen 1",
            1,
            {
                "................",
                "................",
                "................",
                "..#######.......",
                "................",
                "..........#####.",
                "................",
                ".....#########..",
                "################"
            },
            {100.0f, 100.0f},
            tileSize
        },
        Level {
            Environment::openPlain,
            "Open Plains - Screen 2",
            2,
            {
                "................",
                "..........####..",
                "................",
                "..#######.......",
                "................",
                ".....#####......",
                "................",
                "................",
                "################"
            },
            {700.0f, 300.0f},
            tileSize                
        }
    });

    // Swamp
    levels.emplace(Environment::swamp, std::vector<Level> {
        Level {
            Environment::swamp,
            "Swamp - Frog Lake",
            1,
            {
                "................",
                "..........~~~~..",
                "..........~~~~..",
                "..........~~~~..",
                "..........~~~~..",
                "................",
                "................",
                "................",
            },
            {100.0f, 300.0f},
            tileSize,
            {}, // no doors
            // set locations of ItemType(s)
            {
                { ItemType::frog, { 600.0f, 300.0f } }
            }
            }, 
        Level {
            Environment::swamp,
            "Swamp - The Lake of Cute Littles",  // cute littles are frogs
            2,
            {
                "................",
                "................",
                ".....~~~~~~~....",
                ".....~~~~~~~....",
                ".....~~~~~~~....",
                ".....~~~~~~~....",
                ".....~~~~~~~....",
                "................",
                "################"
            },
            {75.0f, 75.0f},
            tileSize
        }
    });
}

Level LevelFactory::CreateLevel(Environment environment, int levelNumber) const
{
    // get the collection of levels for the requested environment
    const auto& enviromentLevels = levels.at(environment);

    // valide the requested level number
    if (levelNumber < 1 || levelNumber > static_cast<int>(enviromentLevels.size())) {
        throw std::out_of_range("Invalid level number");
    }

    // convert the level number to an index
    return enviromentLevels.at(levelNumber - 1);
}

int LevelFactory::GetLevelCount(Environment environment) const
{
    return static_cast<int>(levels.at(environment).size());
}


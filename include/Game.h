#ifndef GAME_CLASS_H
#define GAME_CLASS_H

#include <string>

#include "raylib.h"
#include "Level.h"
#include "LevelFactory.h"
#include "Player.h"
#include "Environment.h"
#include "InventoryUI.h"


class Game {
public:
    explicit Game(Environment startingEnvironment);

    void Initialize();
    void Run();
    
    bool ChangeEnvironment();
    Environment GetNextEnvironment() const;
private:
    // windows configuration
    const int screenWidth = 800;
    const int screenHeight = 450;
    const int tileSize = 50;

    // Game objects
    LevelFactory levelFactory;
    Level currentLevel;
    Player player;
    
    // Inventory UI
    InventoryUI inventoryUI;
    bool inventoryOpen = false;

    // pickup notification
    std::string pickupMessage;
    float pickupMessageTimer = 0.0f;

    bool LoadLevel();
    bool ChangeLevel();
};



#endif // GAME_CLASS_H
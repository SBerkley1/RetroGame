#include "Game.h"

#include <iostream>
#include <stdexcept>


Game::Game(Environment startingEnvironment) 
: tileSize {50}
, levelFactory {tileSize}
, currentLevel {levelFactory.CreateLevel(startingEnvironment, 1)}
, player {200.0f, 35, 35, RED} 
{
    if (!LoadLevel()) {
        throw std::runtime_error("Failed to load initial level");
    }

    // temporary testing key
    // player.AddItem(ItemType::key);
}

void Game::Run()
{
    // here for just tests ////////////////////////////////
    // int amount = player.GetQuantity(ItemType::key);
    // std::cout << "Keys Amount: " << amount << std::endl;
    ///////////////////////////////////////////////////////

    // main game loop
    while (!WindowShouldClose())
    {
        // 'i' opens and closes inventory
        if (IsKeyPressed(KEY_I)) {
            // simple way of changing the bool condition each time 'i' is clicked
            // to be able to open and close inventory UI
            inventoryOpen = !inventoryOpen;
        }
        
        // another option to close inventory UI
        if (inventoryOpen && IsKeyPressed(KEY_ESCAPE)) {
            inventoryOpen = false;
        }

        // if inventory UI is not open you can perform actions
        // this is to prevent actions while inventory UI is open
        if (!inventoryOpen) {
            // 'n' changes level
            if (IsKeyPressed(KEY_N)) {
                // exit game if can't change level
                if (!ChangeLevel()) {
                    CloseWindow();
                    return;
                }
            }

            // 'c' changes environment
            if (IsKeyPressed(KEY_C)) {
                if(!ChangeEnvironment()) {
                    return;
                }
            }

            // 'e' interaction with door
            if (IsKeyPressed(KEY_E)) {
                Rectangle interactionPosition = player.GetInteractionPosition();
                
                // does player have a key?
                bool hasKey = player.GetQuantity(ItemType::key) > 0;

                DoorInteractionResult result = currentLevel.OpenDoorInArea(interactionPosition, hasKey);

                if (result == DoorInteractionResult::lockedDoorOpened) {
                    player.RemoveItem(ItemType::key);

                    // here for tests ///////////////////////////////////
                    // amount = player.GetQuantity(ItemType::key);
                    // std::cout << "Keys Amount: " << amount << std::endl;
                    /////////////////////////////////////////////////////
                }
            }
        
            player.Update(currentLevel.getCollisions(), screenWidth, screenHeight);

            int pickupIndex = currentLevel.CheckItemPickup(player.GetBounds());

            // if picking up item, get item type, add item to player's inventory, then remove item from map
            if (pickupIndex != -1) {
                ItemType itemType = currentLevel.getItemPickups()[pickupIndex].type;

                player.AddItem(itemType);

                currentLevel.RemoveItemPickup(pickupIndex);
            }
        }
                    
        // drawing
        BeginDrawing(); 

        ClearBackground(RAYWHITE);

        currentLevel.Draw(tileSize);
        DrawText(currentLevel.getName().c_str(), 10, 10, 20, GREEN);

        player.Draw();

        // if player opens inventory UI
        if (inventoryOpen) {
            inventoryUI.Draw(player, screenWidth, screenHeight);
        }

        EndDrawing();  
    }
}

bool Game::ChangeEnvironment()
{
    Environment nextEnvironment = currentLevel.getEnvironment();

    ++nextEnvironment;

    currentLevel = levelFactory.CreateLevel(nextEnvironment, 1);

    return LoadLevel();
}


void Game::Initialize()
{
    // initilize the game window
    InitWindow(screenWidth, screenHeight, "RetroGame");

    SetTargetFPS(60);

    SetExitKey(KEY_NULL);
}

bool Game::LoadLevel()
{
    player.SetPosition(currentLevel.getSpawnPosition());

    if (!player.IsValidPosition(currentLevel.getCollisions())) {
        std::cerr << "ERROR: Invalid starting position\n";
        return false;
    }

    return true;
}

bool Game::ChangeLevel()
{
    int nextLevelNumber = currentLevel.getLevelNumber() + 1;

    Environment environment = currentLevel.getEnvironment();

    if (nextLevelNumber > levelFactory.GetLevelCount(environment)) {
        nextLevelNumber = 1;
    }

    currentLevel = levelFactory.CreateLevel(environment, nextLevelNumber);

    if (!LoadLevel()) {
        return false;
    }

    return true;
}

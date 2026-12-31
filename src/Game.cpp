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

    // testing key
    // player.AddItem(ItemType::key);

    // testing potion
    // player.AddItem(ItemType::potion);
    // player.AddItem(ItemType::potion);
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

        // count down for pickup messages
        if (pickupMessageTimer > 0.0f) {
            pickupMessageTimer -= GetFrameTime();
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

            // HERE FOR TESTING HP LOST FROM TAKING DAMAGE //////////////
            if (IsKeyPressed(KEY_H)) {
                player.TakeDamage(10);
                std::cout << "Current HP: " << player.GetHealth() << '/' << player.GetMaxHealth() << std::endl;
            }
            /////////////////////////////////////////////////////////////

            // HERE FOR TESTING POTIONS /////////////////////////////////
            if (IsKeyPressed(KEY_P)) {
                if (player.GetQuantity(ItemType::potion) > 0 && player.GetHealth() < player.GetMaxHealth()) {
                    player.Heal(25);
                    player.RemoveItem(ItemType::potion);
                }
            }
        
            player.Update(currentLevel.getCollisions(), screenWidth, screenHeight);

            int pickupIndex = currentLevel.CheckItemPickup(player.GetBounds());

            // if picking up item, get item type, add item to player's inventory, then remove item from map
            if (pickupIndex != -1) {
                ItemType itemType = currentLevel.getItemPickups()[pickupIndex].type;

                player.AddItem(itemType);

                if (itemType == ItemType::frog) {
                    pickupMessage = "You just caught a cute little!";
                    pickupMessageTimer = 3.0f;
                }

                currentLevel.RemoveItemPickup(pickupIndex);
            }
        }
                    
        // drawing
        BeginDrawing(); 

        ClearBackground(RAYWHITE);

        currentLevel.Draw(tileSize);
        DrawText(currentLevel.getName().c_str(), 10, 10, 20, GREEN);

        player.Draw();

        // pickup message display
        if (pickupMessageTimer > 0.0f) {
            DrawText(
                pickupMessage.c_str(),
                200,
                400,
                20,
                DARKGREEN
            );
        }

        // health display
        DrawText("HP", 10, 40, 20, BLACK);
        float healthPercentage = static_cast<float>(player.GetHealth()) / player.GetMaxHealth();
        DrawRectangle(45, 43, 104, 14, DARKGRAY);
        DrawRectangle(47,45, 100 * healthPercentage, 10, GREEN);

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

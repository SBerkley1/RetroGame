#ifndef PLAYER_CLASS_H
#define PLAYER_CLASS_H

#include "raylib.h"
#include "Inventory.h"
#include <vector>

enum class Direction {
    up,
    down,
    left,
    right
};

class Player { 
public:
    Player(float speed, int width, int height, Color color);

    void Update(const std::vector<Rectangle> &obstacles, int screenWidth, int screenHeight);

    void Draw() const;

    void SetPosition(Vector2 position);

    bool IsValidPosition(const std::vector<Rectangle> &obstacles) const;

    Rectangle GetInteractionPosition() const;

    Direction GetFacingDirection() const;

    Rectangle GetBounds() const;

    // inventory functions
    void AddItem(ItemType type, int quantity = 1);
    bool RemoveItem(ItemType type);
    int GetQuantity(ItemType type) const;
    const std::vector<ItemStack>& GetInventoryItems() const;

private:
    Rectangle bounds;
    float speed;
    Color color;
    Direction facing = Direction::down;

    Inventory inventory;
};


#endif // PLAYER_CLASS_H
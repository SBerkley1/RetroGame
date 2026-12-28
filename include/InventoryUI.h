#ifndef INVENTORY_UI_CLASS_H
#define INVENTORY_UI_CLASS_H

#include "raylib.h"
#include "Player.h"

class InventoryUI {
public:
    void Draw(const Player& player, int screenWidth, int screenHeight) const;

private:
};




#endif // INVENTORY_UI_CLASS_H
#ifndef ITEM_PICKUP_STRUCT_H
#define ITEM_PICKUP_STRUCT_H

#include "raylib.h"
#include "Item.h"

struct ItemPickup {
    ItemType type;
    Vector2 position;
};


#endif // ITEM_PICKUP_STRUCT_H
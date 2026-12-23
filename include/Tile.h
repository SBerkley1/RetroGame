#ifndef TILE_H
#define TILE_H

#include "TileType.h"
#include "DoorState.h"


struct Tile {
    TileType type;
    DoorState doorState = DoorState::closed;
};


#endif // TILE_H
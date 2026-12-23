#ifndef TILE_PROPERTIES_H
#define TILE_PROPERTIES_H

#include "raylib.h"
#include "TileType.h"

struct TileProperties {
    Color color;
    bool blocksMovement;
    bool causesDamage;
    bool isInteractable;
};

TileProperties GetTileProperties(TileType tile);

#endif // TILE_PROPERTIES_H
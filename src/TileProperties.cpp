#include "TileProperties.h"
#include <stdexcept>

// TileProperies { Color color, bool blocksMovement, bool causeDamage, bool isInteractable }

TileProperties GetTileProperties(TileType tile)
{
    
    switch (tile) {
        case TileType::empty:
            return { BLANK, false, false, false };

        case TileType::wall:
            return { GRAY, true, false, false };
        
        case TileType::grass:
            return { DARKGREEN, false, false, false };

        case TileType::water:
            return { DARKBLUE, true, false, false };

        case TileType::door:
            return { DARKBROWN, true, false, true };

        default:
            throw std::logic_error("Unknown tile type");
    }
}

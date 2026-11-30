/*
Implementations of key.h
*/

#include "key.h"
#include "player_movement.h"
#include "level_loading.h"

#include "game.h"

// Check if a tile at a given row and bit-offset is a bomb
static inline int IsKey(int yIndex, int xIndex)
{
    int tile = (currentLevel[yIndex] >> xIndex) & 0xF;
    return (tile == KEY);
}

// Reference to key in level
OBJ_ATTR *key = &obj_buffer[0];

// Coordinates of door in level
int doorY = 0;
int doorX = 0;

void PickupKey() 
{
    unsigned int *data = 0;
    int tempYTile = 0;
    int tempXTile = 0;
    // switch (facingDirection) 
    // {
    //     case UP:
    //         tempYTile = yTileIndex - 2;
    //         tempXTile = xTileIndex;
    //         break;
    //     case DOWN:
    //         tempYTile = yTileIndex + 2;
    //         tempXTile = xTileIndex;
    //         break;
    //     case LEFT:
    //         tempYTile = yTileIndex;
    //         tempXTile = xTileIndex - 4;
    //         if (tempXTile < 0)
    //         {
    //             tempXTile = 28;
    //             tempYTile += 1;
    //         }
    //         break;
    //     case RIGHT:
    //         tempYTile = yTileIndex;
    //         tempXTile = xTileIndex + 4;
    //         if (tempXTile > 28)
    //         {
    //             tempXTile = 0;
    //             tempYTile -= 1;
    //         }
    //         break;
    //     default:
    //         break;
    // }
    tempYTile = yTileIndex;
    tempXTile = xTileIndex;

    data = &currentLevel[tempYTile];
    if (IsKey(tempYTile, tempXTile))
    { // pick up key
        // Replace the key tile with a standard ground tile
        *data = (GROUND << tempXTile) | (*data & ~(0xF << tempXTile)); 
        key->attr2 = ((GROUND * 4) | PAL_1);

        // Open door
        unsigned int *doorData = &currentLevel[doorY];
        *doorData = (DOOR << doorX) | (*doorData & ~(0xF << doorX));
        
        door->attr2 = ((DOOR * 4) | PAL_1);
    }
}
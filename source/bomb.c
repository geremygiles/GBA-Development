/*
Implementations of bomb.h
*/

#include "bomb.h"
#include "player_movement.h"
#include "level_loading.h"

#include "game.h"

int bombCount = 3;


// Check if a tile at a given row and bit-offset is a bomb
static inline int IsBomb(int yIndex, int xIndex)
{
    int tile = (currentLevel[yIndex] >> xIndex) & 0xF;
    return (tile == BOMB);
}

void BombInteract() 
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
    if (IsBomb(tempYTile, tempXTile))
    { // pick up bomb
        // Replace the bomb tile with a standard ground tile
        *data = (GROUND << tempXTile) | (*data & ~(0xF << tempXTile)); 
        player->attr2 = KEY * 4;
        bombCount++;
    }
    else 
    { // place bomb
        // Replace the bomb tile with a standard ground tile
        *data = (BOMB << tempXTile) | (*data & ~(0xF << tempXTile)); 
        player->attr2 = DOOR * 4;
        bombCount--;
    }
}
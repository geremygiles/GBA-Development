#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "tile_rendering.h"

extern int xTileIndex;
extern int yTileIndex;

enum eDirections
{
    UP, LEFT, DOWN, RIGHT
};

extern int facingDirection;

#define NO_FLIP   0x0000
#define H_FLIP    0x1000
#define FLIP_MASK 0x1000

void GetPlayerStartPos();
void MovePlayer();

void CheckCollision(int *deltaX, int *deltaY);

void HidePlayer();

#endif
/*
The functions needed for loading the levels for my game.
Geremy Giles
11/21/2026
*/

#ifndef LEVEL_LOADING_H
#define LEVEL_LOADING_H

#include "tile_rendering.h"
// Tile types
#define EMPTY_TILE  0
#define BRKEN_GRND  1
#define FRCTR_GRND  2
#define GROUND      3
#define DSTRCT_WALL 4
#define BOMB        5
#define KEY         6
#define WALL        7
#define PLAYER      8
#define DOOR        9
#define LCKED_DOOR  10
#define LINE_DELIM  15

// Current level
extern unsigned int currentLevel[20];

// Load a level into RAM
void LoadLevel(const unsigned int *levelToLoad);

// Create tiles for the specified data
u16 CreateTiles(u32 *data, u16 startIndex, int wordIndex);

// Palette indices
#define PAL_0 0x0000
#define PAL_1 0x1000

#endif
#ifndef GAME_H

#define GAME_H

#include "tile_rendering.h"

// Double buffer for the OAM
extern OBJ_ATTR obj_buffer[128];

// Player reference
extern OBJ_ATTR *player;

// Door reference
extern OBJ_ATTR *door;

extern int objCount;

extern int levelIndex;

void CopySpriteData();

void LoadNextLevel();

void RestartGame();

void RestartLevel();

#endif
/*
A simple project for learning how sprites are rendered on the GBA. 
Geremy Giles
11/15/2026
*/

#include "game.h"

#include <string.h>
#include "toolkit.h"

#include "tile_rendering.h"
#include "sprites.h"

#include "levels.h"
#include "level_loading.h"

#include "player_movement.h"

#include "bomb.h"
#include "key.h"

// Input data
u32 __key_curr, __key_prev = 0;

// Create the double buffer for the OAM
OBJ_ATTR obj_buffer[128];

// Player reference
OBJ_ATTR *player = &obj_buffer[0];

// Door reference
OBJ_ATTR *door = &obj_buffer[0];

// Current level index
int levelIndex = -1;

// Objects in game
int objCount = 0;

int main()
{
    // Set the display to Mode 0 for simple tiles, with background 0
    //REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;
    // Enable objects and set the mapping mode to 1D 
    REG_DISPCNT = DCNT_OBJ | DCNT_1D;

    #pragma region Level Loading

    // Copy the sprite data and palettes into VRAM
    CopySpriteData();

    // Initialize all sprites
    oam_init(obj_buffer, 128);

    // Load first level
    LoadNextLevel();

    // Copy buffer to OAM
    oam_copy(oam_mem, obj_buffer, 128);

    #pragma endregion

    // Game loop
    while (1) 
    {
        vsync();
        
        readInput();

        // Check for level reloads
        if (key_down(KEY_START)) { RestartGame(); }
        if (key_down(KEY_SELECT)) { RestartLevel(); }

        if (key_down(KEY_A)) { PickupKey(); }

        MovePlayer();

        // Copy to OAM
        oam_copy(oam_mem, obj_buffer, 128);
    }

    return 0;
}



void LoadNextLevel()
{
    levelIndex++;

    // Avoid loading nonexistent levels
    if (levelIndex < levelCount)
    {
        // Load the level
        LoadLevel(levels[levelIndex]);

        GetPlayerStartPos();
    }
    else 
    {
        // Restart the game
        RestartGame();
    }
    
}

void RestartGame() 
{
    // Current level index
    levelIndex = -1;
    LoadNextLevel();
}

void RestartLevel()
{
    LoadLevel(levels[levelIndex]);
    GetPlayerStartPos();
}

void CopySpriteData()
{
    // tile palette
    memcpy(obj_pal_mem, tilePal, tilePalLen);
    
    // normal ground
    memcpy(&tile_mem[4][GROUND * 4], groundTiles, groundTilesLen);
    
    // walls
    memcpy(&tile_mem[4][WALL * 4], wallStandardTiles, wallStandardTilesLen);
    // memcpy(obj_pal_mem[7], groundPal, groundPalLen);

    // bomb
    //memcpy(&tile_mem[4][BOMB * 4], bombTiles, bombTilesLen);

    // key
    memcpy(&tile_mem[4][KEY * 4], keyTiles, keyTilesLen);
    // player
    memcpy(&tile_mem[4][PLAYER * 4], playerTiles, playerTilesLen);

    // door
    memcpy(&tile_mem[4][DOOR * 4], doorTiles, doorTilesLen);

    // locked door
    memcpy(&tile_mem[4][LCKED_DOOR * 4], lockedDoorTiles, lockedDoorTilesLen);
}




#include "player_movement.h"

#include "toolkit.h"
#include "level_loading.h"
#include "game.h"
#include "levels.h"

// Player speed 
const u32 playerMoveSpeed = 1;

// Player current direction
int facingDirection = RIGHT;

int flip = 0;

// Player position
int playerX = 0; 
int playerY = 0;

// Player tile position, set in level loading
int xTileIndex = 0;
int yTileIndex = 0;

// Tickers to increment tile
int xTicker = 8;
int yTicker = 8;

void GetPlayerStartPos() 
{
    playerY = player->attr0 & YPOS_MASK;
    playerX = player->attr1 & XPOS_MASK;

    // Reset all movement variables
    xTicker = 8;
    yTicker = 8;
}

// Check if a tile is the door
static inline int IsDoor(int yIndex, int xIndex)
{
    int tile = (currentLevel[yIndex] >> xIndex) & 0xF;
    return (tile == DOOR);
}

void MovePlayer() 
{
    // Create vector of intended movement
    int deltaX = 0; int deltaY = 0;

    // Calculate deltas with move speed
    deltaX = tri_bool_horz() * playerMoveSpeed;
    deltaY = tri_bool_vert() * playerMoveSpeed;

    // Check the intended movement against the tiles in that area
    CheckCollision(&deltaX, &deltaY);

    // Update player direction
    if (tri_bool_horz() != 0) facingDirection = 2 + tri_bool_horz();
    else if (tri_bool_vert() != 0) facingDirection = 1 + tri_bool_vert();

    // Apply to postion
    playerX += deltaX; 
    playerY += deltaY; 

    xTicker += deltaX;
    yTicker += deltaY; 

    // Check tickers for tile updates
    if (xTicker > 15)
    { // Moving right, decrement offset to update tile pos
        xTicker = 0;
        xTileIndex -= 4;
        if (xTileIndex < 0)
        {
            xTileIndex = 28;
            yTileIndex += 1;
        }
    }
    else if (xTicker < 0)
    { // Moving left, increment offset
        xTicker = 15;
        xTileIndex += 4;
        if (xTileIndex > 28) 
        {
            xTileIndex = 0;
            yTileIndex -= 1;
        }
    }

    if (yTicker > 15)
    { // Moving down, increment word index
        yTicker = 0;
        yTileIndex += 2;
    }
    else if (yTicker < 0)
    { // Moving up, decrement index
        yTicker = 15;
        yTileIndex -= 2;
    }

    // Sprite flipping
    if (deltaX < 0) flip = H_FLIP;
    else if (deltaX > 0) flip = NO_FLIP;

    player->attr1 = (player->attr1 & ~FLIP_MASK) | (flip & FLIP_MASK);

    // Screen looping
    // clamp the positions before applying to object
    if (playerX > 240) playerX = -TILE_SIZE;
    else if (playerX < -TILE_SIZE) playerX = 240;

    if (playerY > 160) playerY = -TILE_SIZE;
    else if (playerY < -TILE_SIZE) playerY = 160;

    // Update the players Y and X with attr0 and attr1, respectively
    player->attr0 = (player->attr0 & ~YPOS_MASK) | (playerY & YPOS_MASK);
    player->attr1 = (player->attr1 & ~XPOS_MASK) | (playerX & XPOS_MASK);

    // Check if the player has reached the door
    if (IsDoor(yTileIndex, xTileIndex)) 
    {
        LoadNextLevel();
    }
    
}

// Check if a tile at a given row and bit-offset is a wall
static inline int IsWall(int yIndex, int xIndex)
{
    if (xIndex > 28) 
        {
            xIndex = 0;
            yIndex -= 1;
        }
    else if (xIndex < 0)
    {
        xIndex = 28;
        yIndex += 1;
    }

    int tile = (currentLevel[yIndex] >> xIndex) & 0xF;
    return (tile == WALL || tile == DSTRCT_WALL);
}

void CheckCollision(int *deltaX, int *deltaY) 
{
    int originalDeltaX = *deltaX;
    int originalDeltaY = *deltaY;

    // --- HORIZONTAL MOVEMENT (DELTA X) ---
    if ((xTicker + originalDeltaX + 7) > 15) 
    { // Moving into tile right
        int targetXShift = xTileIndex - 4;
        if (IsWall(yTileIndex, targetXShift))
        {
            *deltaX = 0;
        }
        else if (originalDeltaY == 0) // Only corner-nudge if player isn't already pressing Up/Down
        {
            if (IsWall(yTileIndex - 2, targetXShift) && yTicker < 8)
            {
                *deltaY += playerMoveSpeed;
            }
            else if (IsWall(yTileIndex + 2, targetXShift) && yTicker > 8)
            {
                *deltaY -= playerMoveSpeed;
            }
        }
    }
    else if ((xTicker + originalDeltaX - 8) < 0)
    { // Moving into tile left
        int targetXShift = xTileIndex + 4;
        if (IsWall(yTileIndex, targetXShift))
        {
            *deltaX = 0;
        }
        else if (originalDeltaY == 0)
        {
            if (IsWall(yTileIndex - 2, targetXShift) && yTicker < 8)
            {
                *deltaY += playerMoveSpeed;
            }
            else if (IsWall(yTileIndex + 2, targetXShift) && yTicker > 8)
            {
                *deltaY -= playerMoveSpeed;
            }
        }
    }
    else
    { // Staying in current horizontal tile
        if (IsWall(yTileIndex, xTileIndex))
        {
            *deltaX = 0;
        }
    }

    // --- VERTICAL MOVEMENT (DELTA Y) ---
    if ((yTicker + originalDeltaY + 7) > 15)
    { // Moving into tile down
        int targetYIdx = yTileIndex + 2;
        if (IsWall(targetYIdx, xTileIndex))
        {
            *deltaY = 0;
        }
        else if (originalDeltaX == 0) // Only corner-nudge if player isn't already pressing Left/Right
        {
            if (IsWall(targetYIdx, xTileIndex + 4) && xTicker < 8)
            {
                *deltaX += playerMoveSpeed;
            }
            else if (IsWall(targetYIdx, xTileIndex - 4) && xTicker > 8)
            {
                *deltaX -= playerMoveSpeed;
            }
        }
    }
    else if ((yTicker + originalDeltaY - 8) < 0)
    { // Moving into tile up
        int targetYIdx = yTileIndex - 2;
        if (IsWall(targetYIdx, xTileIndex))
        {
            *deltaY = 0;
        }
        else if (originalDeltaX == 0)
        {
            if (IsWall(targetYIdx, xTileIndex + 4) && xTicker < 8)
            {
                *deltaX += playerMoveSpeed;
            }
            else if (IsWall(targetYIdx, xTileIndex - 4) && xTicker > 8)
            {
                *deltaX -= playerMoveSpeed;
            }
        }
    }
    else
    { // Staying in current vertical tile
        if (IsWall(yTileIndex, xTileIndex))
        {
            *deltaY = 0;
        }
    }
}

void HidePlayer() 
{
    player->attr0 = (player->attr0 & ~ATTR0_HIDE) | (ATTR0_HIDE);
}
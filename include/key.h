/*
Contains the code for picking up the key in the level
Geremy Giles
11/29/2026
*/

#ifndef KEY_H

#define KEY_H
#include "tile_rendering.h"

// Reference to key in level
extern OBJ_ATTR *key;

// Coordinates of door in level
extern int doorY;
extern int doorX;

// Pick up key
extern void PickupKey();

#endif
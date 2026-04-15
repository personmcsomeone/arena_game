//wall.h
#pragma once
#include <raylib.h>
#include "globals.h"

typedef struct Wall{
    
} Wall;

typedef struct World{
    int level;
    //Rectangle arenaBounds;
    Vector2 playerSpawn;
    Tile map[MAP_HEIGHT][MAP_WIDTH];
} World;

void World_Init(World* world);
void World_Init_TileSet(Tile map[MAP_HEIGHT][MAP_WIDTH]);
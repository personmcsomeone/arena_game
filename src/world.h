#pragma once
#include <raylib.h>

typedef struct Wall{
    
} Wall;


typedef struct World{
    int level;
    Rectangle arenaBounds;
    Vector2 playerSpawn;
    Wall Walls[99];
} World;

void World_Init(World* world);
#pragma once
#include <raylib.h>
#define MAX_ENEMIES 100
#define MAP_WIDTH  64
#define MAP_HEIGHT 64
#define TILE_SIZE  32

typedef struct{
    Vector2 pos;
    float collisionRadius;
    unsigned int active;
}Bullet;

typedef enum {
    TILE_FLOOR,
    TILE_WALL
} TileType;

typedef struct {
    TileType type;
} Tile;


//const int targetFPS = 60;
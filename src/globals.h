#pragma once
#include <raylib.h>
#define MAX_ENEMIES 100

typedef struct{
    Vector2 pos;
    float collisionRadius;
    unsigned int active;
}Bullet;

//const int targetFPS = 60;
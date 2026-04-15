// game.h
#pragma once
#include "globals.h"
#include "player.h"
#include "enemy.h"
#include "world.h"
#include <raylib.h>

typedef struct Game
{
    Player player;
    Enemy enemies[MAX_ENEMIES];
    World world;
    Camera2D gameCamera;

    float deltaTime;
    int score;
    bool isGameOver;
} Game;



void Game_Init(Game* game);
void Game_Update(Game* game);
void Camera_Init(Camera2D* camera, Vector2 target);
void Game_Draw(Game* game);
void Game_Unload(Game* game);
void Game_UpdateCamera(Camera2D* camera, Vector2 target, float playerOffset);
void ResolveTileCollision(Player* p, Tile map[MAP_HEIGHT][MAP_WIDTH]);

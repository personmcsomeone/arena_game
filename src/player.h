#pragma once
#include <raylib.h>

typedef struct Player
{
    Vector2 position;
    Rectangle bounds;
    float speed;
} Player;

void Player_Init(Player* player, Vector2 spawn);
void Player_Update(Player* player, float dt, Rectangle arenaBounds);
void Player_Draw(Player* player);
void Player_checkBounds(Player* player, Rectangle bounds);
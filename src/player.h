//player.h
#pragma once
#include <raylib.h>
#include <raymath.h>
#include "globals.h"

typedef struct Player
{
    Vector2 position;
    Rectangle bounds;
    float speed;

    float attackDir; //angle of attack. 
    unsigned int playerAttacking;
    unsigned int attackType;
    float attackCooldown;

    
    
} Player;

void Player_Init(Player* player, Vector2 spawn);
void Player_Update(Player* player, Camera2D gameCamera, float dt);
void Player_Draw(Player* player);
void Player_checkBounds(Player* player, Rectangle bounds);
void Player_Move(Player* player, float dt);
void Player_Attack(Player* player, Camera2D camera, float dt);

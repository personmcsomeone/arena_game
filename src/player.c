#include "player.h"

void Player_Update(Player* player, float dt, Rectangle arenaBounds)
{
    if (IsKeyDown(KEY_D)) player->position.x += player->speed * dt;
    if (IsKeyDown(KEY_A)) player->position.x -= player->speed * dt;
    if (IsKeyDown(KEY_W)) player->position.y -= player->speed * dt;
    if (IsKeyDown(KEY_S)) player->position.y += player->speed * dt;

    Player_checkBounds(player, arenaBounds);

    //gravity
    //float grav = 20;
    //player->position.y += grav * dt;

    player->bounds.x = player->position.x;
    player->bounds.y = player->position.y;
}

void Player_Draw(Player* player)
{
    DrawRectangleRec(player->bounds, BLUE);
}

void Player_Init(Player* player, Vector2 spawn){
    player->position.x = spawn.x;
    player->position.y = spawn.y;
    player->bounds.x = player->position.x;
    player->bounds.y = player->position.y;
    player->bounds.width = 100;
    player->bounds.height = 100;
    player->speed = 200.0f;
}

void Player_checkBounds(Player* player, Rectangle bounds){
    //check right wall
    //if((player->position.x + player->bounds.width/2) > (bounds.x + bounds.width)){
    if((player->position.x + player->bounds.width) > (bounds.x + bounds.width)){
        player->position.x -= ((player->position.x + player->bounds.width) - (bounds.x + bounds.width));
    }
    //check left wall
    if((player->position.x) < (bounds.x)){
        player->position.x += ((bounds.x) - (player->position.x));
    }
    //check bottom wall
    if((player->position.y + player->bounds.height) > (bounds.y + bounds.height)){
        player->position.y -= ((player->position.y + player->bounds.height) - (bounds.y + bounds.height));
    }
    //check top wall
    if((player->position.y) < (bounds.y)){
        player->position.y += ((bounds.y) - (player->position.y));
    }
}
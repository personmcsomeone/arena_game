#include "player.h"

void Player_Move(Player* player, float dt){
    if ( (IsKeyDown(KEY_D) && IsKeyDown(KEY_A)) || (IsKeyDown(KEY_W) && IsKeyDown(KEY_S)) ){
        if (IsKeyDown(KEY_D)) player->position.x += player->speed * dt;
        if (IsKeyDown(KEY_A)) player->position.x -= player->speed * dt;
        if (IsKeyDown(KEY_W)) player->position.y -= player->speed * dt;
        if (IsKeyDown(KEY_S)) player->position.y += player->speed * dt;
    }
    else if (IsKeyDown(KEY_D) && IsKeyDown(KEY_W)){
        player->position.x += .707 * player->speed * dt;
        player->position.y -= .707 * player->speed * dt;
    }
    else if (IsKeyDown(KEY_A) && IsKeyDown(KEY_W)){
        player->position.x -= .707 * player->speed * dt;
        player->position.y -= .707 * player->speed * dt;
    }
    else if (IsKeyDown(KEY_D) && IsKeyDown(KEY_S)){
        player->position.x += .707 * player->speed * dt;
        player->position.y += .707 * player->speed * dt;
    }
    else if (IsKeyDown(KEY_A) && IsKeyDown(KEY_S)){
        player->position.x -= .707 * player->speed * dt;
        player->position.y += .707 * player->speed * dt;
    }
    else {
        if (IsKeyDown(KEY_D)) player->position.x += player->speed * dt;
        if (IsKeyDown(KEY_A)) player->position.x -= player->speed * dt;
        if (IsKeyDown(KEY_W)) player->position.y -= player->speed * dt;
        if (IsKeyDown(KEY_S)) player->position.y += player->speed * dt;
    }
}

void Player_Attack(Player* player, Camera2D gameCamera, float dt){

    if(player->attackCooldown > .000001 && player->playerAttacking){
        player->attackCooldown -= dt;
    }
    else{
        player->playerAttacking = 0;
    
        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
            Vector2 mousePosGameWorld = GetScreenToWorld2D(GetMousePosition(), gameCamera);
            Vector2 dir = Vector2Subtract(mousePosGameWorld, player->position);
            player->attackDir = atan2f(-dir.y, dir.x);
            player->attackType = 1; //normal attack
            player->attackCooldown = 1.0;
            player->playerAttacking = 1;
        }
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Vector2 mousePosGameWorld = GetScreenToWorld2D(GetMousePosition(), gameCamera);
            Vector2 dir = Vector2Subtract(mousePosGameWorld, player->position);
            player->attackDir = atan2f(-dir.y, dir.x);
            player->attackType = 2; //second attack
            player->attackCooldown = 1.0;
            player->playerAttacking = 1;
        }
    }
}

void Player_Update(Player* player, Camera2D gameCamera, float dt, Rectangle arenaBounds)
{
    Player_Move(player, dt);

    Player_checkBounds(player, arenaBounds);

    Player_Attack(player, gameCamera, dt);

    player->bounds.x = player->position.x - player->bounds.width/2.0;
    player->bounds.y = player->position.y - player->bounds.height/2.0;
}

void Player_Draw(Player* player)
{
    int lineThk = 10;
    int lineLn = 200;
    DrawRectangleRec(player->bounds, LIGHTGRAY);

    if(player->playerAttacking){
        Vector2 lineStart = {0};
        Vector2 lineEnd = {0};
        Color attackColor = Fade(LIME, player->attackCooldown);
        float r = sqrt(2 * pow(player->bounds.height/2.0 - 25 ,2));
        lineStart.x = player->position.x + cos(player->attackDir) * r;
        lineStart.y = player->position.y - sin(player->attackDir) * r;
        lineEnd.x = player->position.x + cos(player->attackDir) * (r + lineLn);
        lineEnd.y = player->position.y - sin(player->attackDir) * (r + lineLn);
        DrawLineEx(lineStart, lineEnd, lineThk, attackColor);
    }
}

void Player_Init(Player* player, Vector2 spawn){
    player->position.x = spawn.x;
    player->position.y = spawn.y;
    player->bounds.x = player->position.x;
    player->bounds.y = player->position.y;
    player->bounds.width = 100;
    player->bounds.height = 100;
    player->speed = 200.0f;
    player->attackDir = 0.0;
    player->playerAttacking = 0;
    player->attackType = 0;
    player->attackCooldown = 0;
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

#include "game.h"

void Game_Update(Game* game)
{
    if (game->isGameOver) return;

    Player_Update(&game->player, game->gameCamera, game->deltaTime, game->world.arenaBounds);
    //Enemy_UpdateAll(game->enemies, MAX_ENEMIES, game->deltaTime);
    //World_Update(&game->world, game->deltaTime);
    Game_UpdateCamera(&game->gameCamera, game->player.position, 0);

    // Example collision check
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (CheckCollisionRecs(game->player.bounds, game->enemies[i].bounds))
        {
            game->isGameOver = true;
        }
    }
}

void Game_Draw(Game* game)
{
    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode2D(game->gameCamera);
    
    Vector2 mousePosScreen = GetMousePosition();
    Vector2 mousePosGame = GetScreenToWorld2D(mousePosScreen, game->gameCamera);

    DrawRectangleGradientEx(game->world.arenaBounds,RED, MAGENTA, BLUE, PURPLE);

    for (int i = 0; i < MAX_ENEMIES; i++){
        //Enemy_Draw(&game->enemies[i]);
    }

    Player_Draw(&game->player);

    //DrawLineEx(game->player.position, mousePosGame, 3, GREEN);

    if (game->isGameOver){
        DrawText("GAME OVER", 500, 300, 40, RED);
    }
    
    EndMode2D();
    //DrawHud

    DrawText(TextFormat("Pos X:%.2f Y:%.2f", game->player.position.x, game->player.position.y), 10, 10, 30, RAYWHITE);
    DrawText(TextFormat("Mouse Game X:%.2f Y:%.2f", mousePosGame.x, mousePosGame.y), 10, 45, 30, RAYWHITE);
    DrawText(TextFormat("Mouse Screen X:%.2f Y:%.2f", mousePosScreen.x, mousePosScreen.y), 10, 80, 30, RAYWHITE);

    EndDrawing();    
}

void Camera_Init(Camera2D* camera, Vector2 target){
    camera->target = target;
    camera->rotation = 0.0;
    camera->offset = (Vector2){0.0,0.0};
    camera->zoom = 1.0;
}

void Game_Init(Game* game){
    World_Init(&game->world);
    
    Player_Init(&(game->player), game->world.playerSpawn);

    //init camera
    Camera_Init(&game->gameCamera, game->player.position);

    game->deltaTime = 0;

    game->isGameOver = false;

    game->score = 0;
}

void Game_UpdateCamera(Camera2D* camera, Vector2 target, float playerOffset){
    camera->target = target;
    camera->offset.x = GetScreenWidth()/2 - playerOffset;
    camera->offset.y = GetScreenHeight()/2 - playerOffset;

    if(IsKeyPressed(KEY_UP)){
        camera->zoom += .2;
    }
    if(IsKeyPressed(KEY_DOWN)){
        camera->zoom -= .2;
    }
}

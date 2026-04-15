//game.c
#include "game.h"

void Game_Update(Game* game)
{
    if (game->isGameOver) return;
    //clean this up
    Vector2 input = {
        IsKeyDown(KEY_D) - IsKeyDown(KEY_A),
        IsKeyDown(KEY_S) - IsKeyDown(KEY_W)
        };

    if (Vector2Length(input) > 0)
        input = Vector2Normalize(input);

    // ---- X AXIS ----
    game->player.position.x += input.x * game->player.speed * game->deltaTime;

    game->player.bounds.x = game->player.position.x - game->player.bounds.width/2;
    ResolveTileCollision(&game->player, game->world.map);

    // ---- Y AXIS ----
    game->player.position.y += input.y * game->player.speed * game->deltaTime;

    game->player.bounds.y = game->player.position.y - game->player.bounds.height/2;
    ResolveTileCollision(&game->player, game->world.map);

    // Update bounds fully after movement
    game->player.bounds.x = game->player.position.x - game->player.bounds.width/2;
    game->player.bounds.y = game->player.position.y - game->player.bounds.height/2;

    // Player logic (non-movement)
    Player_Update(&game->player, game->gameCamera, game->deltaTime);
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

    //DrawRectangleGradientEx(game->world.arenaBounds,RED, MAGENTA, BLUE, PURPLE);
    for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {

        Color c = (game->world.map[y][x].type == TILE_WALL) 
                    ? DARKGRAY 
                    : LIGHTGRAY;

        DrawRectangle(
            x * TILE_SIZE,
            y * TILE_SIZE,
            TILE_SIZE,
            TILE_SIZE,
            c
        );
    }
}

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

void ResolveTileCollision(Player* p, Tile map[MAP_HEIGHT][MAP_WIDTH]) {
    int minX = (int)((p->position.x - p->bounds.width/2) / TILE_SIZE);
    int maxX = (int)((p->position.x + p->bounds.width/2) / TILE_SIZE);
    int minY = (int)((p->position.y - p->bounds.height/2) / TILE_SIZE);
    int maxY = (int)((p->position.y + p->bounds.height/2) / TILE_SIZE);

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {

            if (x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT)
                continue;

            if (map[y][x].type == TILE_WALL) {

                Rectangle tileRect = {
                    x * TILE_SIZE,
                    y * TILE_SIZE,
                    TILE_SIZE,
                    TILE_SIZE
                };

                if (CheckCollisionRecs(p->bounds, tileRect)) {

                    // Compute overlap
                    float dx = (p->bounds.x + p->bounds.width/2) - (tileRect.x + tileRect.width/2);
                    float dy = (p->bounds.y + p->bounds.height/2) - (tileRect.y + tileRect.height/2);

                    float overlapX = (p->bounds.width/2 + tileRect.width/2) - fabs(dx);
                    float overlapY = (p->bounds.height/2 + tileRect.height/2) - fabs(dy);

                    // Resolve along smallest axis
                    if (overlapX < overlapY) {
                        if (dx > 0)
                            p->position.x += overlapX;
                        else
                            p->position.x -= overlapX;
                    } else {
                        if (dy > 0)
                            p->position.y += overlapY;
                        else
                            p->position.y -= overlapY;
                    }

                    // Update bounds after correction
                    p->bounds.x = p->position.x - p->bounds.width/2;
                    p->bounds.y = p->position.y - p->bounds.height/2;
                }
            }
        }
    }
}
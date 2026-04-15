//world.c
#include "world.h"

void World_Init(World* world){
    //world->arenaBounds.x = 0;
    //world->arenaBounds.y = 0;
    //world->arenaBounds.width = 2000;
    //world->arenaBounds.height = 1600;

    world->level = 0;

    world->playerSpawn.x =  TILE_SIZE * 2;
    world->playerSpawn.y =  TILE_SIZE * 2;;

    World_Init_TileSet(world->map);
}

void World_Init_TileSet(Tile map[MAP_HEIGHT][MAP_WIDTH]){
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {

            // Border walls
            if (x == 0 || y == 0 || x == MAP_WIDTH-1 || y == MAP_HEIGHT-1) {
                map[y][x].type = TILE_WALL;
            } else {
                map[y][x].type = TILE_FLOOR;
            }

            // Example obstacle
            if (x > 10 && x < 20 && y == 15) {
                map[y][x].type = TILE_WALL;
            }
        }
    }
}
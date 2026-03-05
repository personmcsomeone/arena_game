#include "world.h"

void World_Init(World* world){
    world->arenaBounds.x = 0;
    world->arenaBounds.y = 0;
    world->arenaBounds.width = 2000;
    world->arenaBounds.height = 1600;

    world->level = 0;

    world->playerSpawn.x = 1000;
    world->playerSpawn.y = 800;
}
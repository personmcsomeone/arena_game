#pragma once
#include <raylib.h> 

typedef struct Enemy
{
    unsigned int enemyType;
    
    Vector2 position;
    Rectangle bounds;
    float speed;

    float attackDir; //angle of attack. 
    float attackRadius;
    unsigned int enemyAttacking;
    unsigned int attackType;
    float attackCooldown;

} Enemy;

void Enemy_Init(Enemy* enemy);
void Enemy_Update(Enemy* enemy, float dt);
void Enemy_Draw(Enemy* enemy);
//
// Created by Ryane on 2025-09-24.
//

#ifndef SNAKE_SNAKE_FUNCTIONS_H
#define SNAKE_SNAKE_FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include "map_functions.h"

#define UP 'w'
#define RIGHT 'a'
#define DOWN 's'
#define LEFT 'd'
#define APPLE 'A'

typedef struct Snake {
    int isHead;
    int position;
    char velocity;
    struct Snake* next;
    struct Snake* prev;
} Snake;

struct Snake* generate_snake(Map* map);

char check_valid_velocity (Snake* snake, char new_vel);

short ate_apple(Map map, Snake* snake);

int position_transfer(char direction, int position, Map map);

void move_snake(Snake* snake, Map* map);

void checkloss(Snake* snake, Map map);

void free_snake(Snake* snake);

#endif //SNAKE_SNAKE_FUNCTIONS_H

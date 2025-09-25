//
// Created by Ryane on 2025-09-24.
//

#ifndef SNAKE_MAP_FUNCTIONS_H
#define SNAKE_MAP_FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>

struct Snake;
typedef struct Snake Snake;

typedef struct Map {
    char* layout;
    int width;
    int height;
} Map;

void generate_apple(Map* map);

Map generate_map(int numApples, int width, int height);

void update_map(Map* map, Snake* snake);

void print_map(Map map);

//void update_map(char*map, int* snake_pos, char dir, int width, int height);


#endif //SNAKE_MAP_FUNCTIONS_H

//
// Created by Ryane on 2025-09-24.
//
#include <stdio.h>
#include <stdlib.h>
#include "map_functions.h"
#include "snake_functions.h"

void generate_apple(Map* map) {
    int size = (map->width + 2) * (map->height + 2);
    int apple_pos;

    short isSpace = 0;

    for(int i = 0; i < size; i++) {
        if(map->layout[i] == '.') {
            isSpace = 1;
        }
    }
    if(isSpace) {
        do {
            apple_pos = rand() % size;
        } while(map->layout[apple_pos] != '.');

        map->layout[apple_pos] = 'A';
    }
}

Map generate_map(int numApples, int width, int height) {
    //check if too many apples
    if(numApples >= width*height) {
        exit(1);
    }

    //create the empty map layout using a char array
    char* layout = (char*)malloc((width+2)*(height+2)*sizeof(char));
    if(layout == NULL) {
        exit(1);
    }
    for(int i = 0; i < (width+2)*(height+2); i++) {
        int row = i / (width+2);
        int col = i % (width+2);
        if(row == 0 || row == (height+1) || col == 0 || col == width+1) {
            layout[i] = '0';
        }
        else {
            layout[i] = '.';
        }
    }

    Map map = {layout, width, height};

    //initialize where snake
    // will start so an apple cant spawn there
    int snake_starting_pos = ((map.height/2)+1) * (map.width+2) + 2;
    map.layout[snake_starting_pos] = 'S';

    //generate apples
    for(int i = 0; i < numApples; i++) {
        generate_apple(&map);
    }

    return map;
}

void update_map(Map* map, Snake* snake) {
    Snake* current = snake;
    for(int i = 0; i < (map->width+2)*(map->height+2); i++) {
        if(map->layout[i] == APPLE || map->layout[i] == '0') {
            continue;
        }
        else {
            map->layout[i] = '.';
        }
    }
    while (current != NULL) {
        if(current->isHead) {
            map->layout[current->position] = 'S';
        }
        else {
            map->layout[current->position] = 's';
        }
        current = current->next;
    }
}

void print_map(Map map) {
    for(int i = 0; i < map.height+2; i++) {
        for(int j = 0; j < map.width+2; j++) {
            printf("%3c", map.layout[i * (map.width+2) + j]);
        }
        printf("\n");
    }
}

void free_map(Map* map) {
    free(map->layout);
}
//
// Created by Ryane on 2025-09-24.
//

#include <stdio.h>
#include <stdlib.h>
#include "map_functions.h"
#include "snake_functions.h"


struct Snake* generate_snake(Map* map) {
    struct Snake* newSnake = (struct Snake*) malloc(sizeof(struct Snake));
    if (!newSnake) {
        printf("no memory");
        exit(1);
    }
    newSnake->position = ((map->height/2)+1) * (map->width+2) + 2;
    newSnake->velocity = LEFT;
    newSnake->isHead = 1;
    newSnake->next = NULL;
    newSnake->prev = NULL;

    map->layout[newSnake->position] = 'S';

    return newSnake;
}

char check_valid_velocity (Snake* snake, char new_vel) {
    if (new_vel == UP) {
        return (snake->velocity == DOWN) ? DOWN: UP;
    }
    else if (new_vel == LEFT) {
        return (snake->velocity == RIGHT) ? RIGHT: LEFT;
    }
    else if (new_vel == DOWN) {
        return (snake->velocity == UP) ? UP: DOWN;
    }
    else if (new_vel == RIGHT) {
        return (snake->velocity == LEFT) ? LEFT: RIGHT;
    }
    else {
        return snake->velocity;
    }
}

short ate_apple(Map map, Snake* snake) {
    if(map.layout[snake->position] == APPLE) {
        return 1;
    }
    else {
        return 0;
    }
}

int position_transfer(char direction, int position, Map map) {
    switch (direction) {
        case UP:
            position -= (map.width+2);
            break;
        case RIGHT:
            position -= 1;
            break;
        case DOWN:
            position += (map.width+2);
            break;
        case LEFT:
            position += 1;
            break;
    }
    return position;
}

int move_snake(Snake* snake, Map* map) {
    Snake* current = snake;
    int ateApple = 0;

    //updates moves nodes in velocity direction
    while(current != NULL) {
        current->position = position_transfer(current->velocity, current->position, *map);
        if(current->isHead == 1) {
            if (checkloss(current, *map)) {
                return 1;
            }
            if (ate_apple(*map, snake)) {
                ateApple = 1;
            }
        }
        current = current->next;
    }

    //makes a new node if snake eats apple
    if(ateApple) {
        current = snake;
        while(current->next != NULL) {
            current = current->next;
        }

        Snake* newTail = (Snake*) malloc(sizeof(Snake));
        if(!newTail) {
            printf("no memory");
            exit (1);
        }
        newTail->velocity = current->velocity;
        newTail->isHead = 0;
        newTail->next = NULL;
        newTail->prev = current;
        char dir = (current->velocity == UP) ? DOWN :
                   (current->velocity == DOWN) ? UP :
                   (current->velocity == LEFT) ? RIGHT :
                   (current->velocity == RIGHT) ? LEFT :
                   current->velocity;
        newTail->position = position_transfer(dir, current->position, *map);
        current->next = newTail;
        generate_apple(map);
    }

    current = snake;
    //get to last node
    while(current->next != NULL) {
        current = current->next;
    }

    //update velocities
    while(current->prev != NULL) {
        current->velocity = current->prev->velocity;
        current = current->prev;
    }
    return 0;
}

int checkloss(Snake* snake, Map map) {
    //check if snake hit border
    if (map.layout[snake->position] == '0' ||
        map.layout[snake->position] == 's') {
        free_map(&map);
        free_snake(snake);
        return 1;
    }
    return 0;
}

void free_snake(Snake* snake) {
    Snake* current = snake;
    while (current != NULL) {
        Snake* next = current->next;
        free(current);
        current = next;
    }
}
#include <stdio.h>
#include <stdlib.h>
#include "map_functions.h"
#include "snake_functions.h"
#include <time.h>

int main() {
    int width = 9;
    int height = 9;

    srand(time(NULL));

    Map game_map = generate_map(2, width, height);
    Snake* snake_head = generate_snake(&game_map);
    char input;

    while(1) {
        print_map(game_map);
        scanf(" %c", &input);
        input = check_valid_velocity(snake_head, input);
        snake_head->velocity = input;
        move_snake(snake_head, &game_map);
        update_map(&game_map, snake_head);
    }
}

#include <stdio.h>
#include <stdlib.h>
#include "map_functions.h"
#include "snake_functions.h"
#include <time.h>
#include <conio.h>
#include <windows.h>

int main() {
    int width = 9;
    int height = 9;

    srand(time(NULL));

    Map game_map = generate_map(2, width, height);
    Snake* snake_head = generate_snake(&game_map);
    char input = RIGHT;

    while(1) {
        if (_kbhit()) {
            char ch = _getch();
            input = check_valid_velocity(snake_head, ch);
            snake_head->velocity = input;
        }

        print_map(game_map);
        if (move_snake(snake_head, &game_map)) {
            printf("LOSER!");
            break;
        }
        update_map(&game_map, snake_head);


        Sleep(600); // sleep for 200 ms
    }
    return 0;
}

/** core.c
 *
 * The core implementation of the Crossy Road game logic.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core.h"

/* Generate a random integer between `start` and `end` (excluded) */
int crossy_randint(int start, int end) {
    return rand() % (end - start + 1) + start;
}

/* The possible obstacles to have in a line */
const CrossyObstacle CROSSY_OBSTACLES[CROSSY_NUMBER_OF_OBSTACLES] = {
    {.name = "Stone", .direction = CROSSY_NO_MOVE, .speed = 0},
    {.name = "Car", .direction = CROSSY_LEFT, .speed = 3},
    {.name = "Truck", .direction = CROSSY_LEFT, .speed = 2},
    {.name = "Log", .direction = CROSSY_RIGHT, .speed = 2},
    {.name = "Turtle", .direction = CROSSY_RIGHT, .speed = 1},
};

CrossyObstacle crossy_get_random_obstacle() {
    return CROSSY_OBSTACLES[crossy_randint(0, CROSSY_NUMBER_OF_OBSTACLES - 1)];
}

CrossyLine crossy_generate_line() {
    CrossyLine line = {
        .type = crossy_get_random_obstacle(),
    };
    for (int i = 0; i < CROSSY_LINE_SIZE; i++) {
        line.current_state[i] = false;
    }
    return line;
}

CrossyMap *crossy_create_map(int window) {
    CrossyMap *map = malloc(sizeof(CrossyMap));
    map->window    = window;
    map->lines     = malloc(window * sizeof(CrossyLine));
    int BATCH      = crossy_randint(1, 3);
    int i          = 0;
    while (i < window) {
        const CrossyLine current_line = crossy_generate_line();
        for (int j = 0; j < BATCH && i < window; j++, i++) {
            map->lines[i] = current_line;
        }
        i += BATCH;
    }
    const CrossyLine last_line = crossy_generate_line();
    i -= BATCH;
    for (size_t j = 0; j < window - i; j++) {
        map->lines[i + j] = last_line;
    }
    return map;
}

void crossy_destroy_map(CrossyMap *map) {
    for (int i = 0; i < map->window; i++) {
        free(map->lines[i].current_state);
    }
    free(map->lines);
}

void crossy_move_obstacles_in_line(CrossyLine *line) {
    // The direction changes the way we scan the obstacles
    // to avoid overwriting them
    switch (line->type.direction) {
        case CROSSY_LEFT:
            for (int i = 0; i < CROSSY_LINE_SIZE; i++) {
                if (line->current_state[i]) {
                    line->current_state[i] = false;
                    if (i - line->type.speed >= 0) {
                        line->current_state[i - line->type.speed] = true;
                    }
                }
            }
            break;
        case CROSSY_RIGHT:
            for (int i = CROSSY_LINE_SIZE - 1; i >= 0; i--) {
                if (line->current_state[i]) {
                    line->current_state[i] = false;
                    if (i + line->type.speed < CROSSY_LINE_SIZE) {
                        line->current_state[i + line->type.speed] = true;
                    }
                }
            }
            break;
        default:
            break;
    }
}

void crossy_move_obstacles(CrossyMap *map) {
    for (int i = 0; i < map->window; i++) {
        crossy_move_obstacles_in_line(&map->lines[i]);
    }
}

void crossy_slide_window(CrossyMap *map) {
    // Decreasing the current batch
    map->current_batch--;
    // If the current batch is not empty, we do nothing
    if (map->current_batch > 0)
        return;
    // Generating a new batch
    map->current_batch = crossy_randint(1, 3);
    // Freeing the first lines
    for (size_t i = 0; i < map->current_batch; i++) {
        free(map->lines[i].current_state);
    }
    // Moving the lines down
    for (size_t i = 0; i < map->window - map->current_batch; i++) {
        map->lines[i] = map->lines[i + map->current_batch];
    }
    // Creating new lines
    for (size_t i = map->window - map->current_batch; i < map->window; i++) {
        map->lines[i] = crossy_generate_line();
    }
}

const CrossyModule Crossy = {
    .OBSTACLES           = CROSSY_OBSTACLES,
    .LINE_SIZE           = CROSSY_LINE_SIZE,
    .NUMBER_OF_OBSTACLES = CROSSY_NUMBER_OF_OBSTACLES,
    .randint             = crossy_randint,
    .get_random_obstacle = crossy_get_random_obstacle,
    .generate_line       = crossy_generate_line,
    .move_obstacles      = crossy_move_obstacles,

    // Important functions
    .create_map   = crossy_create_map,
    .slide_window = crossy_slide_window,
    .destroy_map  = crossy_destroy_map,
};

// TODO: Implement Player movements

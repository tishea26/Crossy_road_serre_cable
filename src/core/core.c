/** core.c
 *
 * The core implementation of the Crossy Road game logic.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core.h"
#include "utils/random.h"

/* The possible obstacles to have in a line */
const CrossyObstacle CROSSY_OBSTACLES[CROSSY_NUMBER_OF_OBSTACLES] = {
    {.name = "Stone", .direction = CROSSY_NO_MOVE, .speed = 0, .safe = false},
    {.name = "Car", .direction = CROSSY_LEFT, .speed = 3, .safe = false},
    {.name = "Truck", .direction = CROSSY_LEFT, .speed = 2, .safe = false},
    {.name = "Log", .direction = CROSSY_RIGHT, .speed = 2, .safe = true},
    {.name = "Turtle", .direction = CROSSY_RIGHT, .speed = 1, .safe = true},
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

    // Randomly place obstacles in the line (25% chance for each cell)
    for (int i = 0; i < CROSSY_LINE_SIZE; i++) {
        if (crossy_randint(0, 100) < 25) {
            line.current_state[i] = true;
        }
    }

    return line;
}

CrossyMap *crossy_create_map(int window) {
    CrossyMap *map = malloc(sizeof(CrossyMap));
    if (map == NULL) {
        return NULL; // TODO(anise): Handle
    }

    map->window        = window;
    map->current_batch = crossy_randint(1, 3);
    map->lines         = malloc(window * sizeof(CrossyLine));

    if (map->lines == NULL) {
        free(map);
        return NULL; // TODO(anise): Handle
    }

    int BATCH = crossy_randint(1, 3);
    int i     = 0;
    while (i < window) {
        const CrossyLine current_line = crossy_generate_line();
        for (int j = 0; j < BATCH && i < window; j++, i++) {
            map->lines[i] = current_line;
        }
        BATCH = crossy_randint(1, 3);
    }

    return map;
}

void crossy_destroy_map(CrossyMap *map) {
    if (map == NULL) {
        return;
    }

    free(map->lines);
    free(map);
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
            // Add new obstacles from the right
            for (int i = CROSSY_LINE_SIZE - line->type.speed;
                 i < CROSSY_LINE_SIZE; i++) {
                if (crossy_randint(0, 100) <
                    20) { // 20% chance for new obstacle
                    line->current_state[i] = true;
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
            // Add new obstacles from the left
            for (int i = 0; i < line->type.speed; i++) {
                if (crossy_randint(0, 100) <
                    20) { // 20% chance for new obstacle
                    line->current_state[i] = true;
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

    // Moving the lines down (no need to free since we're reusing the memory)
    for (size_t i = 0; i < map->window - map->current_batch; i++) {
        map->lines[i] = map->lines[i + map->current_batch];
    }

    // Creating new lines
    for (size_t i = map->window - map->current_batch; i < map->window; i++) {
        map->lines[i] = crossy_generate_line();
    }
}

// Player movement functions
CrossyPlayer *crossy_create_player() {
    CrossyPlayer *player = malloc(sizeof(CrossyPlayer));
    if (player == NULL) {
        return NULL; // TODO(anise): Handle
    }
    player->current_line     = 0;
    player->current_position = CROSSY_LINE_SIZE / 2;
    player->score            = 0;
    return player;
}

bool crossy_move_player(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction) {
    if (player == NULL || map == NULL) {
        return false;
    }

    int new_line     = player->current_line;
    int new_position = player->current_position;

    switch (direction) {
        case CROSSY_PLAYER_UP:
            if (new_line < map->window - 1) {
                new_line++;
                player->score++; // Increase score when moving forward
            }
            break;

        case CROSSY_PLAYER_DOWN:
            if (new_line > 0) {
                new_line--;
            }
            break;

        case CROSSY_PLAYER_LEFT:
            if (new_position > 0) {
                new_position--;
            }
            break;

        case CROSSY_PLAYER_RIGHT:
            if (new_position < CROSSY_LINE_SIZE - 1) {
                new_position++;
            }
            break;

        default:
            return false;
    }

    // Check if the new position has an obstacle
    if (map->lines[new_line].current_state[new_position]) {
        return false; // Collision detected
    }

    // Update player position
    player->current_line     = new_line;
    player->current_position = new_position;

    return true;
}

bool crossy_colliding(CrossyMap *map, CrossyPlayer *player) {
    if (player == NULL || map == NULL) {
        return false;
    }

    // On an obstacle (true) and safe (true) => false
    // On an obstacle (true) and not safe (false) => true
    // Not on an obstacle (false) and safe (true) => true
    // Not on an obstacle (false) and not safe (false) => false

    // Check if player is on an obstacle
    bool on_obstacle = map->lines[player->current_line]
                           .current_state[player->current_position];
    bool obstacle_safety = map->lines[player->current_line].type.safe;

    // XOR
    return (on_obstacle || obstacle_safety) &&
           !(on_obstacle && obstacle_safety);
}

const CrossyDirectionEnum CROSSY_DIRECTION = {
    .NO_MOVE = CROSSY_NO_MOVE, .LEFT = CROSSY_LEFT, .RIGHT = CROSSY_RIGHT};

const CrossyPlayerDirectionEnum CROSSY_PLAYER_DIRECTION = {
    .UP    = CROSSY_PLAYER_UP,
    .DOWN  = CROSSY_PLAYER_DOWN,
    .LEFT  = CROSSY_PLAYER_LEFT,
    .RIGHT = CROSSY_PLAYER_RIGHT};

const CrossyModule Crossy = {.OBSTACLES           = CROSSY_OBSTACLES,
                             .LINE_SIZE           = CROSSY_LINE_SIZE,
                             .NUMBER_OF_OBSTACLES = CROSSY_NUMBER_OF_OBSTACLES,
                             .Direction           = CROSSY_DIRECTION,
                             .PlayerDirection     = CROSSY_PLAYER_DIRECTION,

                             .randint             = crossy_randint,
                             .get_random_obstacle = crossy_get_random_obstacle,
                             .generate_line       = crossy_generate_line,
                             .move_obstacles      = crossy_move_obstacles,

                             // Important functions
                             .create_map   = crossy_create_map,
                             .slide_window = crossy_slide_window,
                             .destroy_map  = crossy_destroy_map,

                             // Player functions
                             .create_player = crossy_create_player,
                             .move_player   = crossy_move_player,
                             .colliding     = crossy_colliding};

#include <stdbool.h>
#include <stdlib.h>

#include "map.h"
#include "obstacle.h"
#include "player.h"
#include "utils/random.h"

/**
 * LINE MANAGEMENT
 */

/**
 * @brief Generate an empty line with random obstacle type
 * @return Newly generated Line
 */
static CrossyLine crossy_generate_line(size_t size,
                                       double obstacle_probability) {

    CrossyLine line = {.type          = crossy_random_obstacle_type(),
                       .current_state = malloc(sizeof(bool) * size)};

    if (!line.current_state) {
        exit(1); // TOOD(anise): Handle
    }

    // Randomly place obstacles in the line
    double threshold = obstacle_probability * 100;
    for (size_t i = 0; i < size; i++) {
        line.current_state[i] = crossy_randint(0, 100) < threshold;
    }

    return line;
}

/**
 * @brief Free all resources associated with the line
 * @param line Pointer to the Line to destroy
 */
static void crossy_destroy_line(CrossyLine line) { free(line.current_state); }

/**
 * @brief Move obstacles in a single line according to their direction and speed
 * @param line Pointer to the Line to update
 * @return `true` if the player is out of the map, `false` otherwise
 * @note The `player` parameter should only be set different to NULL if the
 * player is on the given line
 */
static bool crossy_move_obstacles_in_line(CrossyPlayer *player, CrossyLine line,
                                          size_t size,
                                          double obstacle_probability) {
    CrossyObstacle obstacle          = crossy_type_to_obstacle(line.type);
    double         threshold         = obstacle_probability * 100;
    bool           player_out_of_map = false;
    // The direction changes the way we scan the obstacles
    // to avoid overwriting them
    switch (obstacle.direction) {
        case CROSSY_MOVE_LEFT:
            for (size_t i = 0; i < size; i++) {
                if (line.current_state[i]) {
                    line.current_state[i] = false;
                    if (i - obstacle.speed >= 0) {
                        line.current_state[i - obstacle.speed] = true;
                        if (player != NULL && player->current_position == i) {
                            // If the player is on the line, we need to move it
                            player->current_position = i - obstacle.speed;
                        }
                    } else {
                        // If the player is on the line, we need to move it
                        player_out_of_map =
                            (player != NULL && player->current_position == i);
                    }
                }
            }
            // Add new obstacles from the right
            for (size_t i = size - obstacle.speed; i < size; i++) {
                if (crossy_randint(0, 100) < threshold) {
                    line.current_state[i] = true;
                }
            }
            break;
        case CROSSY_MOVE_RIGHT:
            for (size_t i = size - 1; i >= 0; i--) {
                if (line.current_state[i]) {
                    line.current_state[i] = false;
                    if (i + obstacle.speed < size) {
                        line.current_state[i + obstacle.speed] = true;
                        if (player != NULL && player->current_position == i) {
                            // If the player is on the line, we need to move it
                            player->current_position = i + obstacle.speed;
                        }
                    } else {
                        // If the player is on the line, we need to move it
                        player_out_of_map =
                            (player != NULL && player->current_position == i);
                    }
                }
            }
            // Add new obstacles from the left
            for (size_t i = 0; i < obstacle.speed; i++) {
                if (crossy_randint(0, 100) < threshold) {
                    line.current_state[i] = true;
                }
            }
            break;
        default:
            break;
    }
    return player_out_of_map;
}

/**
 * MAP MANAGEMENT
 */

CrossyMap *crossy_create_map(size_t window, size_t line_size) {
    CrossyMap *map = malloc(sizeof(CrossyMap));
    if (map == NULL) {
        return NULL; // TODO(anise): Handle
    }

    map->window        = window;
    map->current_batch = crossy_randint(1, 3);
    map->line_size     = line_size;
    map->lines         = malloc(window * sizeof(CrossyLine));

    if (!map->lines) {
        free(map);
        return NULL; // TODO(anise): Handle
    }

    size_t BATCH = crossy_randint(1, 3);
    size_t i     = 0;
    while (i < window) {
        const CrossyLine current_line = crossy_generate_line(line_size, .25);
        for (size_t j = 0; j < BATCH && i < window; j++, i++) {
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

    for (size_t i = 0; i < map->window; i++) {
        crossy_destroy_line(map->lines[i]);
    }

    free(map->lines);
    free(map);
}

bool crossy_move_obstacles(CrossyMap *map, CrossyPlayer *player) {
    if (map == NULL || player == NULL) {
        return false;
    }
    unsigned int current_line      = player != NULL ? player->current_line : -1;
    bool         player_out_of_map = false;
    // If the player is on an inverted obstacle, we need to move the player
    // alongside the obstacle
    for (size_t i = 0; i < map->window; i++) {
        player_out_of_map =
            player_out_of_map ||
            crossy_move_obstacles_in_line(current_line == i ? player : NULL,
                                          map->lines[i], map->line_size, .2);
    }
    return player_out_of_map;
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
        map->lines[i] = crossy_generate_line(map->line_size, .25);
    }
}

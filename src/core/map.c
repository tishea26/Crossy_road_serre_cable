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
                       .current_state = NULL};

    line.current_state = malloc(sizeof(bool) * size);
    if (!line.current_state) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }

    // Randomly place obstacles in the line
    double threshold = obstacle_probability * 100;
    for (size_t i = 0; i < size; i++) {
        line.current_state[i] = crossy_randint(0, 100) < threshold;
    }

    return line;
}

/**
 * @brief Generate an empty line with the given obstacle type
 * @return Newly generated Line
 */
static CrossyLine crossy_generate_line_with_type(size_t size,
                                                 double obstacle_probability,
                                                 CrossyObstacleType type) {

    CrossyLine line = {.type = type, .current_state = NULL};

    line.current_state = malloc(sizeof(bool) * size);
    if (!line.current_state) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }

    // Randomly place obstacles in the line
    double threshold = obstacle_probability * 100;
    for (size_t i = 0; i < size; i++) {
        line.current_state[i] = crossy_randint(0, 100) < threshold;
    }

    return line;
}

void crossy_destroy_line(CrossyLine line) { free(line.current_state); }

/**
 * @brief Copy the line
 * @param line The line to copy
 * @return A copy of the line
 * @note The caller is responsible for freeing the returned line
 */
static CrossyLine crossy_copy_line(size_t size, CrossyLine line) {
    CrossyLine copy    = {.type = line.type, .current_state = NULL};
    copy.current_state = malloc(sizeof(bool) * size);
    if (!copy.current_state) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < size; i++) {
        copy.current_state[i] = line.current_state[i];
    }
    return copy;
}

/**
 * @brief Move obstacles in a single line according to their direction and speed
 * @param line The line to update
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
                    if (i >= obstacle.speed) {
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
            // `int i` is important here, because we want it to be signed
            // to avoid unsigned underflow
            for (int i = size - 1; i >= 0; i--) {
                if (line.current_state[i]) {
                    line.current_state[i] = false;
                    if (i + obstacle.speed < size) {
                        line.current_state[i + obstacle.speed] = true;
                        if (player != NULL &&
                            player->current_position == (unsigned int)i) {
                            // If the player is on the line, we need to move it
                            player->current_position = i + obstacle.speed;
                        }
                    } else {
                        // If the player is on the line, we need to move it
                        player_out_of_map =
                            (player != NULL &&
                             player->current_position == (unsigned int)i);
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
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    map->window          = window;
    map->remaining_lines = 0;
    map->line_size       = line_size;
    map->lines           = malloc(window * sizeof(CrossyLine));

    if (!map->lines) {
        free(map);
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    size_t i = 0;
    while (i < window) {
        // Batch size for this iteration
        size_t batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE + 1);
        batch_size = (i + batch_size > window) ? (window - i) : batch_size;

        // The line for this batch
        CrossyLine current_line = crossy_generate_line(line_size, .25);

        // For each line in the batch, create a deep copy
        for (size_t j = 0; j < batch_size; j++) {
            map->lines[i + j].type          = current_line.type;
            map->lines[i + j].current_state = malloc(sizeof(bool) * line_size);

            if (!map->lines[i + j].current_state) {
                // Clean up previously allocated memory
                for (size_t k = 0; k <= i + j; k++) {
                    crossy_destroy_line(map->lines[k]);
                }
                free(map->lines);
                free(map);
                return NULL;
            }

            // Copy the current state
            for (size_t k = 0; k < line_size; k++) {
                map->lines[i + j].current_state[k] =
                    current_line.current_state[k];
            }
        }

        // Free the template line
        crossy_destroy_line(current_line);

        // Move to the next batch
        i += batch_size;
        // Keeping the last batch size as remaining lines before the next batch
        map->remaining_lines = batch_size;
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

CrossyMap *crossy_copy_map(CrossyMap *map) {
    if (map == NULL) {
        return NULL;
    }

    CrossyMap *copy = malloc(sizeof(CrossyMap));
    if (copy == NULL) {
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    copy->window          = map->window;
    copy->remaining_lines = map->remaining_lines;
    copy->line_size       = map->line_size;
    copy->lines           = malloc(map->window * sizeof(CrossyLine));

    if (!copy->lines) {
        free(copy);
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    for (size_t i = 0; i < map->window; i++) {
        copy->lines[i] = crossy_copy_line(map->line_size, map->lines[i]);
    }

    return copy;
}

bool crossy_move_obstacles(CrossyMap *map, CrossyPlayer *player) {
    if (map == NULL) {
        return false;
    }
    unsigned int current_line =
        player != NULL ? player->current_line : map->window + 1;
    bool player_out_of_map = false;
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
    map->remaining_lines--;
    // If the current batch is not empty, we do nothing
    if (map->remaining_lines > 0)
        return;

    // Generating new lines
    size_t batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE + 1);
    batch_size        = (map->window < batch_size) ? map->window : batch_size;

    // Generating a new batch
    // This will be decreased on each call to crossy_slide_window until it
    // reaches 0, at which point we will generate a new batch
    // and reset the current batch to the batch size
    map->remaining_lines = batch_size;

    // Freeing the lines
    for (size_t i = 0; i < batch_size; i++) {
        crossy_destroy_line(map->lines[i]);
    }

    // Moving the lines down
    for (size_t i = 0; i < map->window - batch_size; i++) {
        map->lines[i] = map->lines[i + batch_size];
    }

    // The line for this batch
    CrossyLine current_line = crossy_generate_line(map->line_size, .25);

    // For each line in the batch, create a new line with the same type
    CrossyObstacleType batch_type    = crossy_random_obstacle_type();
    size_t             window_offset = map->window - batch_size;
    for (size_t j = 0; j < batch_size; j++) {
        size_t index = window_offset + j;

        // Make sure index is within bounds
        if (index >= map->window) {
            // (should not happen, but just in case)
            break;
        }

        // Don't need to free `map->lines[index]` here, because the lines moved
        // down and are still in use
        map->lines[index] =
            crossy_generate_line_with_type(map->line_size, .25, batch_type);
    }

    // Free the template line
    crossy_destroy_line(current_line);
}

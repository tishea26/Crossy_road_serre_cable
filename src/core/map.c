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
 * @brief Generate an empty line
 * @return Newly generated Line
 */
static CrossyLine crossy_generate_empty_line(size_t                 size,
                                             CrossyObstacleType     type,
                                             CrossyObstacleMovement direction) {

    CrossyLine line = {
        .type = type, .current_state = NULL, .direction = direction};

    line.current_state = malloc(sizeof(bool) * size);
    if (!line.current_state) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < size; i++) {
        line.current_state[i] = false;
    }

    return line;
}

/**
 * @brief Generate an empty line with the given obstacle type
 * @return Newly generated Line
 */
static CrossyLine
crossy_generate_line_with_type(size_t size, CrossyObstacleType type,
                               CrossyObstacleMovement direction) {

    CrossyLine line = {
        .type = type, .current_state = NULL, .direction = direction};

    line.current_state = malloc(sizeof(bool) * size);
    if (!line.current_state) {
        // TODO(anise): Handle memory allocation failure
        exit(EXIT_FAILURE);
    }

    CrossyObstacle obstacle = crossy_type_to_obstacle(type);

    // Randomly place obstacles in the line
    double threshold = obstacle.probability * 100;
    for (size_t i = 0; i < size; i++) {
        line.current_state[i] = crossy_randint(0, 100) < threshold;
    }

    return line;
}

void crossy_destroy_line(CrossyLine line) {
    if (line.current_state != NULL) {
        free(line.current_state);
    }
}

/**
 * @brief Copy the line
 * @param line The line to copy
 * @return A copy of the line
 * @note The caller is responsible for freeing the returned line
 */
static CrossyLine crossy_copy_line(size_t size, CrossyLine line) {
    CrossyLine copy = {.type = line.type, .current_state = NULL};
    if (line.current_state != NULL) {
        copy.current_state = malloc(sizeof(bool) * size);
        if (!copy.current_state) {
            // TODO(anise): Handle memory allocation failure
            exit(EXIT_FAILURE);
        }
        for (size_t i = 0; i < size; i++) {
            copy.current_state[i] = line.current_state[i];
        }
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
                                          size_t size) {
    CrossyObstacle obstacle          = crossy_type_to_obstacle(line.type);
    double         threshold         = obstacle.probability * 100;
    bool           player_out_of_map = false;
    // The direction changes the way we scan the obstacles
    // to avoid overwriting them
    switch (line.direction) {
        case CROSSY_MOVE_LEFT:
            if (line.current_state[0]) {
                // Remove the obstacle from the previous position
                line.current_state[0] = false;
                // If the player is on the line, we need to move it
                player_out_of_map =
                    (player != NULL && player->current_position <= 0);
            }
            for (size_t i = 1; i < size; i++) {
                if (line.current_state[i]) {
                    const size_t new_position = (size_t)(i - 1);
                    const bool   player_on_obstacle =
                        (player != NULL &&
                         player->current_position == (size_t)i);
                    // Remove the obstacle from the previous position
                    line.current_state[i] = false;
                    // Move the obstacle to the new position
                    line.current_state[new_position] = true;
                    if (player_on_obstacle) {
                        // If the player is on the obstacle, we need to move it
                        player->current_position = new_position;
                    }
                }
            }
            // Add a new obstacle from the right
            if (crossy_randint(0, 100) < threshold) {
                line.current_state[size - 1] = true;
            }
            break;
        case CROSSY_MOVE_RIGHT:
            if (line.current_state[size - 1]) {
                // Remove the obstacle from the previous position
                line.current_state[size - 1] = false;
                // The player is out of the map if it was on the obstacle
                // and the obstacle is moving out of the map
                player_out_of_map =
                    (player != NULL && player->current_position >= size - 1);
            }
            // `int i` is important here, because we want it to be signed
            // to avoid unsigned underflow:
            // If `i` was unsigned, `i >= 0` would always be true,
            // resulting in an infinite loop
            for (int i = size - 2; i >= 0; i--) {
                if (line.current_state[i]) {
                    const size_t new_position = (size_t)(i + 1);
                    const bool   player_on_obstacle =
                        (player != NULL &&
                         player->current_position == (size_t)i);
                    // Remove the obstacle from the previous position
                    line.current_state[i] = false;
                    // Move the obstacle to the new position
                    line.current_state[new_position] = true;
                    if (player_on_obstacle) {
                        // If the player is on the obstacle, we need to move it
                        player->current_position = new_position;
                    }
                }
            }
            // Add a new obstacle from the left
            if (crossy_randint(0, 100) < threshold) {
                line.current_state[0] = true;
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
CrossyMap *crossy_create_map(size_t window_size, size_t line_size) {
    CrossyMap *map = malloc(sizeof(CrossyMap));
    if (map == NULL) {
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    const size_t number_of_lines = window_size + CROSSY_MAX_BATCH_SIZE;

    map->window_size     = window_size;
    map->remaining_lines = 0;
    map->line_size       = line_size;
    map->lines           = malloc(number_of_lines * sizeof(CrossyLine));
    map->tick            = 0;
    map->max_tick        = 1;

    // On sait que `a % (a * b * c) = 0`, `b % (a * b * c) = 0` et `c % (a * b *
    // c) = 0` Donc on peut multiplier le max_tick par le tick_interval de
    // chaque obstacle. (Cela a par ailleurs pour conséquence que
    // `ppcm(a, b, c) <= a * b * c`)
    for (size_t i = 0; i < CROSSY_NUMBER_OF_OBSTACLES; i++) {
        const CrossyObstacle obstacle =
            crossy_type_to_obstacle(CROSSY_OBSTACLE_TYPES[i]);
        if (obstacle.tick_interval != 0) {
            map->max_tick *= obstacle.tick_interval;
        }
    }

    if (!map->lines) {
        free(map);
        return NULL; // TODO(anise): Handle memory allocation failure
    }

<<<<<<< HEAD
    size_t window_offset = 0;
=======
    // Generating a first batch of grass
    size_t batch_size = crossy_randint(3, 5);

    // Make sure the batch size does not exceed the window size
    batch_size = (batch_size > window_size) ? window_size : batch_size;

    // The first line doesn't have any stone
    if (window_size > 0) {
        map->lines[0] =
            crossy_generate_empty_line(line_size, CROSSY_STONE, CROSSY_NO_MOVE);
    }

    // Generate grass for the following lines
    for (size_t batch_line = 1; batch_line < batch_size; batch_line++) {
        map->lines[batch_line] = crossy_generate_line_with_type(
            map->line_size, CROSSY_STONE, CROSSY_NO_MOVE);
    }

    // Continue generating random lines
    size_t window_offset = batch_size;
>>>>>>> main
    while (window_offset < window_size) {
        // Batch size for this iteration
        size_t batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE);
        // Make sure the batch size does not exceed the window size
        batch_size = (window_offset + batch_size > window_size)
                         ? window_size - window_offset
                         : batch_size;

        // For each line in the batch, create a new line with the same type
<<<<<<< HEAD
        CrossyObstacleType batch_type = crossy_random_obstacle_type();
        for (size_t batch_line = 0; batch_line < batch_size; batch_line++) {
            size_t index = window_offset + batch_line;
            map->lines[index] =
                crossy_generate_line_with_type(map->line_size, .25, batch_type);
=======
        CrossyObstacleType     batch_type = crossy_random_obstacle_type();
        CrossyObstacle         obstacle   = crossy_type_to_obstacle(batch_type);
        CrossyObstacleMovement direction  = CROSSY_MOVE_LEFT;
        for (size_t batch_line = 0; batch_line < batch_size; batch_line++) {
            size_t index      = window_offset + batch_line;
            map->lines[index] = crossy_generate_line_with_type(
                map->line_size, batch_type,
                obstacle.fixed ? CROSSY_NO_MOVE : direction);
            // Change the direction for the next line
            direction = (direction == CROSSY_MOVE_LEFT) ? CROSSY_MOVE_RIGHT
                                                        : CROSSY_MOVE_LEFT;
>>>>>>> main
        }

        // Move to the next batch
        window_offset += batch_size;
    }

    // Here window_offset == window_size
    // We need to add a last batch of lines which won't be immediately
    // displayed, but will be used when the player moves up

    // Batch size for this iteration
<<<<<<< HEAD
    size_t batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE);

    // For each line in the batch, create a new line with the same type
    CrossyObstacleType batch_type = crossy_random_obstacle_type();
    for (size_t batch_line = 0; batch_line < batch_size; batch_line++) {
        size_t index = window_size + batch_line;
        map->lines[index] =
            crossy_generate_line_with_type(map->line_size, .25, batch_type);
=======
    batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE);

    // For each line in the batch, create a new line with the same type
    CrossyObstacleType     batch_type = crossy_random_obstacle_type();
    CrossyObstacle         obstacle   = crossy_type_to_obstacle(batch_type);
    CrossyObstacleMovement direction  = CROSSY_MOVE_LEFT;
    for (size_t batch_line = 0; batch_line < batch_size; batch_line++) {
        size_t index      = window_size + batch_line;
        map->lines[index] = crossy_generate_line_with_type(
            map->line_size, batch_type, direction);
        // Change the direction for the next line
        direction = (direction == CROSSY_MOVE_LEFT) ? CROSSY_MOVE_RIGHT
                                                    : CROSSY_MOVE_LEFT;
>>>>>>> main
    }

    // Initialize remaining_lines with the batch size
    map->remaining_lines = batch_size;

    return map;
}

void crossy_destroy_map(CrossyMap *map) {
    if (map == NULL) {
        return;
    }

    size_t total_lines = map->window_size + map->remaining_lines;

    if (map->lines != NULL) {
        for (size_t i = 0; i < total_lines; i++) {
            crossy_destroy_line(map->lines[i]);
            map->lines[i].current_state = NULL;
        }

        // Free the lines array
        free(map->lines);
        map->lines = NULL;
    }
    // Free the map itself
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

    const size_t number_of_lines = map->window_size + CROSSY_MAX_BATCH_SIZE;

    copy->window_size     = map->window_size;
    copy->remaining_lines = map->remaining_lines;
    copy->line_size       = map->line_size;
    copy->lines           = malloc(number_of_lines * sizeof(CrossyLine));

    if (!copy->lines) {
        free(copy);
        return NULL; // TODO(anise): Handle memory allocation failure
    }

    for (size_t i = 0; i < map->window_size + map->remaining_lines; i++) {
        copy->lines[i] = crossy_copy_line(map->line_size, map->lines[i]);
    }

    for (size_t i = map->window_size + map->remaining_lines;
         i < number_of_lines; i++) {
        // Undefined behavior => The user should not use those lines
        copy->lines[i] =
            (CrossyLine){.type = CROSSY_STONE, .current_state = NULL};
    }

    return copy;
}

bool crossy_move_obstacles(CrossyMap *map, CrossyPlayer *player) {
    if (map == NULL) {
        return false;
    }

    // Incrementing the tick
    map->tick++;
    // Check for the tick overflow
    if (map->tick >= map->max_tick) {
        map->tick = 0;
    }

    // Warning: Here we are only considering `map->window_size` lines
    // The lines that are not in the window are not updated

    // Player management
    // If the player is on an inverted obstacle, we need to move the player
    // alongside the obstacle
<<<<<<< HEAD
    unsigned int current_line =
=======
    size_t current_line =
>>>>>>> main
        player != NULL ? player->current_line : map->window_size + 1;
    bool player_out_of_map = false;

    // Moving the obstacles
    for (size_t i = 0; i < map->window_size; i++) {
        CrossyObstacle obstacle = crossy_type_to_obstacle(map->lines[i].type);

        // If the obstacle is not moving, we skip it
<<<<<<< HEAD
        if (obstacle.direction == CROSSY_NO_MOVE ||
            obstacle.tick_interval % map->tick) {
=======
        if (obstacle.fixed || (map->tick % obstacle.tick_interval) != 0) {
>>>>>>> main
            continue;
        }

        player_out_of_map =
            player_out_of_map ||
            crossy_move_obstacles_in_line(current_line == i ? player : NULL,
                                          map->lines[i], map->line_size);
    }

    return player_out_of_map;
}

<<<<<<< HEAD
void crossy_slide_window(CrossyMap *map) {
    if (map == NULL) {
        return;
=======
bool crossy_slide_window(CrossyMap *map, CrossyPlayer *player) {
    if (map == NULL) {
        return false;
>>>>>>> main
    }

    // Moving down one line
    crossy_destroy_line(map->lines[0]);
    for (size_t i = 0; i < map->window_size + CROSSY_MAX_BATCH_SIZE - 1; i++) {
        map->lines[i] = map->lines[i + 1];
    }

    // Decreasing the current batch
    map->remaining_lines--;
<<<<<<< HEAD
=======

    // Moving the player down
    if (player != NULL) {
        if (player->current_line == 0) {
            return false; // The player is out of the map
        }
        player->current_line--;
    }

>>>>>>> main
    // If the current batch is not empty, we just move down the lines
    if (map->remaining_lines > 0)
        return true;

    // Generating new lines
    size_t batch_size = crossy_randint(1, CROSSY_MAX_BATCH_SIZE);
    batch_size =
        (map->window_size < batch_size) ? map->window_size : batch_size;

    // Generating a new batch
    // This will be decreased on each call to crossy_slide_window until it
    // reaches 0, at which point we will generate a new batch
    // and reset the current batch to the batch size
    map->remaining_lines = batch_size;

    // For each line in the batch, create a new line with the same type
<<<<<<< HEAD
    CrossyObstacleType batch_type = crossy_random_obstacle_type();
=======
    CrossyObstacleType     batch_type = crossy_random_obstacle_type();
    CrossyObstacle         obstacle   = crossy_type_to_obstacle(batch_type);
    CrossyObstacleMovement direction  = CROSSY_MOVE_LEFT;
>>>>>>> main
    for (size_t batch_line = 0; batch_line < batch_size; batch_line++) {
        size_t index = map->window_size + batch_line;
        // Don't need to free `map->lines[index]` here, because the lines moved
        // down and are still in use
        map->lines[index] = crossy_generate_line_with_type(
            map->line_size, batch_type, direction);
        // Change the direction for the next line
        direction = (direction == CROSSY_MOVE_LEFT) ? CROSSY_MOVE_RIGHT
                                                    : CROSSY_MOVE_LEFT;
    }
<<<<<<< HEAD
=======
    return true;
>>>>>>> main
}

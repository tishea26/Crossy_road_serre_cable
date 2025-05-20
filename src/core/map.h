/**
 * @file map.h
 * @brief Header file for the Crossy game map
 * @details This file contains the definitions and functions related to
 *         the game map in the Crossy game.
 * @author Anise
 * @version 1.0
 */

#ifndef CROSSY_CORE_MAP_H
#define CROSSY_CORE_MAP_H

// The maximum batch size for the map
// This is the maximum number of lines that can be generated in a single batch
// of obstacles
#define CROSSY_MAX_BATCH_SIZE 3
// This is the maximum speed of the obstacles in blocks per second
#define CROSSY_MAX_SPEED 3

#include <stddef.h>

#include "obstacle.h"

// Forward declaration of CrossyPlayer
typedef struct CrossyPlayer CrossyPlayer;

/**
 * @brief A single line in the game map
 */
typedef struct CrossyLine {
    /* The type of obstacles to find in the line */
    CrossyObstacleType type;
    /* The direction of the obstacles */
    CrossyObstacleMovement direction;
    /* If an obstacle is currently at the given index */
    bool *current_state;
} CrossyLine;

/**
 * @brief Free all resources associated with the line
 * @param line Pointer to the Line to destroy
 */
void crossy_destroy_line(CrossyLine line);

/**
 * @brief A game map
 */
typedef struct CrossyMap {
    /* Number of remaining lines before creating another batch of obstacles */
    size_t remaining_lines;
    /* Size of the sliding window */
    size_t window_size;
    /* Line size */
    size_t line_size;
    /* The actual lines data */
    CrossyLine *lines;
    /* Current tick */
    size_t tick;
    /* The maximum value of the tick before getting reset */
    size_t max_tick;
} CrossyMap;

/**
 * @brief Create a map with the specified window size
 * @param window_size Size of the sliding window
 * @param line_size Size of the lines
 * @note The map is initialized with random obstacles
 * @return Newly created Map
 */
CrossyMap *crossy_create_map(size_t window_size, size_t line_size);

/**
 * @brief Free all resources associated with the map
 * @param map Pointer to the Map to destroy
 */
void crossy_destroy_map(CrossyMap *map);

/**
 * @brief Copy the map
 * @param map The map to copy
 * @return A copy of the map
 * @note The caller is responsible for freeing the returned map
 */
CrossyMap *crossy_copy_map(CrossyMap *map);

/**
 * @brief Move all obstacles in the map
 * @param map Pointer to the Map to update
 * @param player Pointer to the Player to update (can be NULL if not needed)
 * @note The player is only updated if the player is on an obstacle which moves
 * @return `true` if the player is out of the map, `false` otherwise
 */
bool crossy_move_obstacles(CrossyMap *map, CrossyPlayer *player);

/**
 * @brief Slide the window up, generating new lines as needed
 * @param map Pointer to the Map to update
 * @param player Pointer to the Player to update (can be NULL if not needed)
 * @return `true` if the player is out of the map, `false` otherwise
 */
bool crossy_slide_window(CrossyMap *map, CrossyPlayer *player);

#endif // CROSSY_CORE_MAP_H

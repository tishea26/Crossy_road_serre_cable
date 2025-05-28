/**
 * @file player.h
 * @brief Header file for the Crossy game player
 * @details This file contains the definitions and functions related to
 *         the player in the Crossy game.
 * @author Anise
 * @version 1.0
 */

#ifndef CROSSY_CORE_PLAYER_H
#define CROSSY_CORE_PLAYER_H

#include "map.h"

/**
 * @brief The possible movement directions for the player
 */
typedef enum CrossyPlayerDirection {
    /* Player moves up (forward) */
    CROSSY_PLAYER_UP,
    /* Player moves down (backward) */
    CROSSY_PLAYER_DOWN,
    /* Player moves left */
    CROSSY_PLAYER_LEFT,
    /* Player moves right */
    CROSSY_PLAYER_RIGHT,
    /* Player doesn't move */
    CROSSY_PLAYER_NO_MOVE,
} CrossyPlayerDirection;

/**
 * @brief The player's state
 */
typedef struct CrossyPlayer {
    /* The line the player is currently in */
    size_t current_line;
    /* The position of the player in the current line */
    size_t current_position;
    /* Total number of lines the player crossed */
    size_t score;
    /* The maximum line the player has reached in the current window */
    size_t max_line;
} CrossyPlayer;

/**
 * @brief Create a new player at starting position
 * @param map Pointer to the current map
 * @note The player is created at the middle of the first line
 * @return New player instance
 */
CrossyPlayer *crossy_create_player(CrossyMap *map);

/**
 * @brief Free all resources associated with the player
 * @param player Pointer to the player to destroy
 */
void crossy_destroy_player(CrossyPlayer *player);

/**
 * @brief Move the player in the specified direction
 * @param map Pointer to the current map
 * @param player Pointer to the player to move
 * @param direction Direction to move the player
 * @warning While the function accounts for boundaries, it does not check for
 *       collisions with obstacles. Use `crossy_colliding` to check for
 *       collisions after moving the player.
 */
void crossy_move_player(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction);

/**
 * @brief Check if the player is colliding with an obstacle
 * @param map Pointer to the current map
 * @param player Pointer to the player to check
 * @return `true` if game the player is colliding with an obstacle, `false` if
 * fine
 */
bool crossy_colliding(CrossyMap *map, CrossyPlayer *player);

#endif // CROSSY_CORE_PLAYER_H

/** core.h
 *
 * Core of the Crossy Road game logic.
 */

#ifndef CROSSY_CORE_H
#define CROSSY_CORE_H

#include <stdbool.h>
#include <stdlib.h>

#include "map.h"
#include "obstacle.h"
#include "player.h"
#include "utils/stack.h"

typedef struct CrossyObstacleMovementEnum {
    /* When the obstacle shouldn't move */
    CrossyObstacleMovement NO_MOVE;
    /* When the obstacle should move left */
    CrossyObstacleMovement LEFT;
    /* When the obstacle should move right */
    CrossyObstacleMovement RIGHT;
} CrossyObstacleMovementEnum;

typedef struct CrossyPlayerDirectionEnum {
    /* Player moves up (forward) */
    CrossyPlayerDirection UP;
    /* Player moves down (backward) */
    CrossyPlayerDirection DOWN;
    /* Player moves left */
    CrossyPlayerDirection LEFT;
    /* Player moves right */
    CrossyPlayerDirection RIGHT;
    /* Player doesn't move */
    CrossyPlayerDirection NO_MOVE;
} CrossyPlayerDirectionEnum;

/**
 * @brief The core API
 */
typedef struct CrossyModule {
    /* CONSTANTS */
    /* Number of obstacles in the game */
    size_t NUMBER_OF_OBSTACLES;
    /* Predefined obstacles */
    const CrossyObstacleType OBSTACLE_TYPES[CROSSY_NUMBER_OF_OBSTACLES];

    /* ENUMS */
    /* The direction enum for obstacles */
    CrossyObstacleMovementEnum ObstacleMovement;
    /* The direction enum for player */
    CrossyPlayerDirectionEnum PlayerDirection;

    /* MAP FUNCTIONS */
    /**
     * @brief Create a map with the specified window size
     * @param window Size of the sliding window
     * @return Newly created CrossyMap
     *
     */
    CrossyMap *(*create_map)(size_t window, size_t line_size);
    /**
     * @brief Free all resources associated with the map
     * @param map Pointer to the CrossyMap to destroy
     *
     */
    void (*destroy_map)(CrossyMap *map);
    /**
     * @brief Move all obstacles in the map
     * @param map Pointer to the Map to update
     * @param player Pointer to the Player to update (can be NULL if not needed)
     * @note The player is only updated if the player is on an obstacle which
     * moves
     * @return `true` if the player is out of the map, `false` otherwise
     */
    bool (*move_obstacles)(CrossyMap *map, CrossyPlayer *player);
    /**
     * @brief Slide the window up, generating new lines as needed
     * @param map Pointer to the CrossyMap to update
     * @param player Pointer to the CrossyPlayer to update (can be NULL if not
     * needed)
     * @return `true` if the player is out of the map, `false` otherwise
     */
    bool (*slide_window)(CrossyMap *map, CrossyPlayer *player);

    /* NEXT FUNCTIONS */
    /**
     * @brief Generates all possible maps from the given map and pushes them to
     * the stack
     * @param map The base map to modify
     * @param player The player object
     * @param stack The stack to push valid maps to
     * @return The stack with all valid maps
     */
    CrossyMapStack *(*generate_next_maps)(CrossyMap *map, CrossyPlayer *player,
                                          CrossyMapStack *stack);

    /* OBSTACLE FUNCTIONS */
    /**
     * @brief Return a random obstacle type from the predefined obstacles
     * @return Randomly selected CrossyObstacle
     */
    CrossyObstacleType (*random_obstacle_type)(void);
    /**
     * @brief Get the obstacle type with its properties
     * @param type The type of obstacle to get
     * @return The CrossyObstacle with its properties
     */
    CrossyObstacle (*type_to_obstacle)(CrossyObstacleType type);

    /* PLAYER FUNCTIONS */
    /**
     * @brief Create a new player at starting position
     * @param map Pointer to the current map
     * @note The player is created at the middle of the first line
     * @return New player instance
     */
    CrossyPlayer *(*create_player)(CrossyMap *map);

    /**
     * @brief Free all resources associated with the player
     * @param player Pointer to the player to destroy
     */
    void (*destroy_player)(CrossyPlayer *player);

    /**
     * @brief Move the player in the specified direction
     * @param map Pointer to the current map
     * @param player Pointer to the player to move
     * @param direction Direction to move the player
     * @warning While the function accounts for boundaries, it does not check
     * for collisions with obstacles. Use `crossy_colliding` to check for
     *       collisions after moving the player.
     */
    void (*move_player)(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction);

    /**
     * @brief Check if the player is colliding with an obstacle
     * @param map Pointer to the current map
     * @param player Pointer to the player to check
     * @return `true` if game the player is colliding with an obstacle, `false`
     * if fine
     */
    bool (*colliding)(CrossyMap *map, CrossyPlayer *player);

} CrossyModule;

/* Core implementation of the game logic */
extern const CrossyModule Crossy;

#endif /* CROSSY_CORE_H */

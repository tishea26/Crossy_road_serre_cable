/**
 * @file obstacle.h
 * @brief Header file for the Crossy game obstacles
 * @details This file contains the definitions and functions related to
 *          obstacles in the Crossy game.
 * @author Anise
 * @version 1.0
 */

#ifndef CROSSY_CORE_OBSTACLE_H
#define CROSSY_CORE_OBSTACLE_H

#include <stddef.h>

/* Number of obstacles in the game */
#define CROSSY_NUMBER_OF_OBSTACLES 5

typedef enum CrossyObstacleType {
    CROSSY_STONE,
    CROSSY_CAR,
    CROSSY_TRUCK,
    CROSSY_LOG,
    CROSSY_TURTLE
} CrossyObstacleType;

/**
 * @brief The possible movement directions for obstacles
 */
typedef enum CrossyObstacleMovement {
    /* When the obstacle shouldn't move */
    CROSSY_NO_MOVE,
    /* When the obstacle should move left */
    CROSSY_MOVE_LEFT,
    /* When the obstacle should move right */
    CROSSY_MOVE_RIGHT,
} CrossyObstacleMovement;

/**
 * @brief An obstacle type with its properties
 */
typedef struct CrossyObstacle {
    CrossyObstacleType type;
    /* Moving direction of the obstacle */
    CrossyObstacleMovement direction;
    /* Moving speed of the obstacle */
    size_t speed;
    /* If the obstacle is safe, the whole line is an obstacle and stepping on
     * the obstacle is fine */
    bool safe;
} CrossyObstacle;

/**
 * @brief The possible obstacles to have in a line
 */
extern const CrossyObstacleType
    CROSSY_OBSTACLE_TYPES[CROSSY_NUMBER_OF_OBSTACLES];

/**
 * @brief Return a random obstacle type from the predefined obstacles
 * @return Randomly selected Obstacle
 */
CrossyObstacleType crossy_random_obstacle_type(void);

/**
 * @brief Get the obstacle type with its properties
 * @param type The type of obstacle to get
 * @return The obstacle with its properties
 */
CrossyObstacle crossy_type_to_obstacle(CrossyObstacleType type);

#endif // CROSSY_CORE_OBSTACLE_H

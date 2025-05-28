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

#include <stdbool.h>
#include <stddef.h>

/* Number of obstacles in the game */
#define CROSSY_NUMBER_OF_OBSTACLES 6

typedef enum CrossyObstacleType {
    CROSSY_STONE,
    CROSSY_CAR,
    CROSSY_TRUCK,
    CROSSY_LOG,
    CROSSY_TURTLE,
    CROSSY_LILYPOND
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
    /* The type of the obstacle */
    CrossyObstacleType type;
    /* If the obstacle shouldn't move */
    bool fixed;
    /*
    The number of ticks before the obstacle move by one cell.
    This value is ignored if `fixed` is true.
    */
    size_t tick_interval;
    /* If inverted, the collision effect of the obstacle is inverted and instead
     * the player needs to be on top of the obstacle for the collision effect
     * not to fail. */
    bool inverted;
    /* If the obstacle is blocking, the player can't even move on top of the
     * obstacle. This for example is useful with stones: A player would be able
     * to move on a car but at the collision test would fail while the player
     * can't even go on top of the stone so the collision test would not fail.
     */
    bool blocking;
    /* The probability that the obstacle appears in a line */
    double probability;
    /* The length of an obstacle */
    size_t length;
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

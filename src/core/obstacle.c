#include <stdbool.h>

#include "obstacle.h"
#include "utils/random.h"

const CrossyObstacleType CROSSY_OBSTACLE_TYPES[CROSSY_NUMBER_OF_OBSTACLES] = {
    CROSSY_STONE, CROSSY_CAR, CROSSY_TRUCK, CROSSY_LOG, CROSSY_TURTLE};

CrossyObstacleType crossy_random_obstacle_type(void) {
    return CROSSY_OBSTACLE_TYPES[crossy_randint(0, CROSSY_NUMBER_OF_OBSTACLES -
                                                       1)];
}

CrossyObstacle crossy_type_to_obstacle(CrossyObstacleType type) {
    CrossyObstacle obstacle;
    switch (type) {
        case CROSSY_STONE: {
            obstacle.type      = CROSSY_STONE;
            obstacle.direction = CROSSY_NO_MOVE;
            obstacle.speed     = 0;
            obstacle.inverted  = false;
            obstacle.blocking  = true;
            break;
        }
        case CROSSY_CAR: {
            obstacle.type      = CROSSY_CAR;
            obstacle.direction = CROSSY_MOVE_LEFT;
            obstacle.speed     = 3;
            obstacle.inverted  = false;
            obstacle.blocking  = false;
            break;
        }
        case CROSSY_TRUCK: {
            obstacle.type      = CROSSY_TRUCK;
            obstacle.direction = CROSSY_MOVE_LEFT;
            obstacle.speed     = 2;
            obstacle.inverted  = false;
            obstacle.blocking  = false;
            break;
        }
        case CROSSY_LOG: {
            obstacle.type      = CROSSY_LOG;
            obstacle.direction = CROSSY_MOVE_RIGHT;
            obstacle.speed     = 2;
            obstacle.inverted  = true;
            obstacle.blocking  = false;
            break;
        }
        case CROSSY_TURTLE: {
            obstacle.type      = CROSSY_TURTLE;
            obstacle.direction = CROSSY_MOVE_RIGHT;
            obstacle.speed     = 1;
            obstacle.inverted  = true;
            obstacle.blocking  = false;
            break;
        }
        default:
            obstacle.type      = CROSSY_STONE;
            obstacle.direction = CROSSY_NO_MOVE;
            obstacle.speed     = 0;
            obstacle.inverted  = false;
            obstacle.blocking  = true;
            // Handle invalid type by returning a default obstacle
            break;
    }
    return obstacle;
}

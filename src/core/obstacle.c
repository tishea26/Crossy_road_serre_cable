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
            obstacle.type          = CROSSY_STONE;
            obstacle.direction     = CROSSY_NO_MOVE;
            obstacle.tick_interval = 0;
            obstacle.inverted      = false;
            obstacle.blocking      = true;
            obstacle.probability   = 0.25;
            break;
        }
        case CROSSY_CAR: {
            obstacle.type          = CROSSY_CAR;
            obstacle.direction     = CROSSY_MOVE_LEFT;
            obstacle.tick_interval = 2;
            obstacle.inverted      = false;
            obstacle.blocking      = false;
            obstacle.probability   = 0.20;
            break;
        }
        case CROSSY_TRUCK: {
            obstacle.type          = CROSSY_TRUCK;
            obstacle.direction     = CROSSY_MOVE_LEFT;
            obstacle.tick_interval = 3;
            obstacle.inverted      = false;
            obstacle.blocking      = false;
            obstacle.probability   = 0.15;
            break;
        }
        case CROSSY_LOG: {
            obstacle.type          = CROSSY_LOG;
            obstacle.direction     = CROSSY_MOVE_RIGHT;
            obstacle.tick_interval = 4;
            obstacle.inverted      = true;
            obstacle.blocking      = false;
            obstacle.probability   = 0.30;
            break;
        }
        case CROSSY_TURTLE: {
            obstacle.type          = CROSSY_TURTLE;
            obstacle.direction     = CROSSY_MOVE_RIGHT;
            obstacle.tick_interval = 5;
            obstacle.inverted      = true;
            obstacle.blocking      = false;
            obstacle.probability   = 0.40;
            break;
        }
        default:
            obstacle.type          = CROSSY_STONE;
            obstacle.direction     = CROSSY_NO_MOVE;
            obstacle.tick_interval = 0;
            obstacle.inverted      = false;
            obstacle.blocking      = true;
            obstacle.probability   = 0.25;
            // Handle invalid type by returning a default obstacle
            break;
    }
    return obstacle;
}

/** core.c
 *
 * The core implementation of the Crossy Road game logic.
 */
/** core.c
 *
 * The core implementation of the Crossy Road game logic.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core.h"
#include "map.h"
#include "next.h"
#include "obstacle.h"
#include "player.h"
#include "utils/random.h"
#include "utils/stack.h"

const CrossyModule Crossy = {
    .NUMBER_OF_OBSTACLES = CROSSY_NUMBER_OF_OBSTACLES,
    .OBSTACLE_TYPES      = {CROSSY_STONE, CROSSY_CAR, CROSSY_TRUCK, CROSSY_LOG,
                            CROSSY_TURTLE},
    .ObstacleMovement =
        {
            .NO_MOVE = CROSSY_NO_MOVE,
            .LEFT    = CROSSY_MOVE_LEFT,
            .RIGHT   = CROSSY_MOVE_RIGHT,
        },
    .PlayerDirection =
        {
            .UP      = CROSSY_PLAYER_UP,
            .DOWN    = CROSSY_PLAYER_DOWN,
            .LEFT    = CROSSY_PLAYER_LEFT,
            .RIGHT   = CROSSY_PLAYER_RIGHT,
            .NO_MOVE = CROSSY_PLAYER_NO_MOVE,
        },

    .create_map     = crossy_create_map,
    .destroy_map    = crossy_destroy_map,
    .move_obstacles = crossy_move_obstacles,
    .slide_window   = crossy_slide_window,

    .generate_next_maps = crossy_generate_next_maps,

    .random_obstacle_type = crossy_random_obstacle_type,
    .type_to_obstacle     = crossy_type_to_obstacle,

    .create_player  = crossy_create_player,
    .destroy_player = crossy_destroy_player,
    .move_player    = crossy_move_player,
    .colliding      = crossy_colliding,
};

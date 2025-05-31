#include <stdbool.h>
#include <stdlib.h>

#include "player.h"

CrossyPlayer *crossy_create_player(CrossyMap *map) {
    CrossyPlayer *player = malloc(sizeof(CrossyPlayer));
    if (player == NULL) {
        return NULL; // TODO(anise): Handle memory allocation failure
    }
    player->current_line     = 0;
    player->current_position = map->line_size / 2;
    player->score            = 0;
    player->max_line         = 0;
    return player;
}

void crossy_destroy_player(CrossyPlayer *player) {
    if (player == NULL) {
        return;
    }
    free(player);
}

CrossyPlayer crossy_copy_player(CrossyPlayer *player) {
    CrossyPlayer copy;
    if (player == NULL) {
        copy.current_line     = 0;
        copy.current_position = 0;
        copy.score            = 0;
    } else {
        copy.current_line     = player->current_line;
        copy.current_position = player->current_position;
        copy.score            = player->score;
    }
    return copy;
}

void crossy_move_player(CrossyMap *map, CrossyPlayer *player,
                        CrossyPlayerDirection direction) {
    if (player == NULL || map == NULL || direction == CROSSY_PLAYER_NO_MOVE) {
        return;
    }

    size_t new_line     = player->current_line;
    size_t new_position = player->current_position;

    switch (direction) {
        case CROSSY_PLAYER_UP:
            if (new_line < map->window_size - 1) {
                new_line++;
            }
            break;

        case CROSSY_PLAYER_DOWN:
            if (new_line > 0) {
                new_line--;
            }
            break;

        case CROSSY_PLAYER_LEFT:
            if (new_position > 0) {
                new_position--;
            }
            break;

        case CROSSY_PLAYER_RIGHT:
            if (new_position < map->line_size - 1) {
                new_position++;
            }
            break;

        default:
            return;
    }

    CrossyLine next_line = map->lines[new_line];
    bool on_obstacle = next_line.current_state[new_position];

    CrossyObstacle obstacle = crossy_type_to_obstacle(next_line.type);
    if (obstacle.blocking && on_obstacle) {
        // If the player is on an obstacle and the obstacle is blocking, don't
        // move
        return;
    }

    if (new_line > player->max_line) {
        if (direction == CROSSY_PLAYER_UP) {
            player->score++; // Increase score when moving forward for the first
                             // time
        }

        player->max_line = new_line;
    }

    // Update player position
    player->current_line     = new_line;
    player->current_position = new_position;
}

bool crossy_colliding(CrossyMap *map, CrossyPlayer *player) {
    if (player == NULL || map == NULL) {
        return false;
    }

    // On an obstacle (true) and safe (true) => false
    // On an obstacle (true) and not safe (false) => true
    // Not on an obstacle (false) and safe (true) => true
    // Not on an obstacle (false) and not safe (false) => false

    // Check if player is on an obstacle
    CrossyLine current_line = map->lines[player->current_line];
    bool on_obstacle     = current_line.current_state[player->current_position];
    bool obstacle_safety = crossy_type_to_obstacle(current_line.type).inverted;

    // XOR
    return (on_obstacle || obstacle_safety) &&
           !(on_obstacle && obstacle_safety);
}

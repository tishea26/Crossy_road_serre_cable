#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/core.h"

CrossyPlayer *crossy_copy_player_ai(CrossyPlayer *player) {
    CrossyPlayer *copy = malloc(sizeof(CrossyPlayer));
    if (!copy)
        return NULL;
    if (player == NULL) {
        copy->current_line     = 0;
        copy->current_position = 0;
        copy->score            = 0;
    } else {
        copy->current_line     = player->current_line;
        copy->current_position = player->current_position;
        copy->score            = player->score;
    }
    return copy;
}

bool can_go_direction(CrossyMap *map, CrossyPlayer *player,
                      CrossyPlayerDirection dir) {
    CrossyMap    *copiedmap    = crossy_copy_map(map);
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player);
    bool          res          = true;
    Crossy.move_player(copiedmap, copiedplayer, dir);
    if (Crossy.colliding(copiedmap, copiedplayer)) {
        res = false;
    }
    Crossy.destroy_map(copiedmap);
    Crossy.destroy_player(copiedplayer);
    return res;
}

bool safe(CrossyMap *map, CrossyPlayer *player) {
    CrossyMap    *copiedmap    = crossy_copy_map(map);
    CrossyPlayer *copiedplayer = crossy_copy_player_ai(player);
    bool          res          = true;
    Crossy.move_obstacles(copiedmap, copiedplayer);
    if (Crossy.colliding(copiedmap, copiedplayer)) {
        res = false;
    }
    Crossy.destroy_map(copiedmap);
    Crossy.destroy_player(copiedplayer);
    return res;
}

CrossyPlayerDirection choose_direction(CrossyMap *map, CrossyPlayer *player) {
    unsigned int position  = player->current_position;
    unsigned int center    = map->line_size / 2;
    bool         can_left  = can_go_direction(map, player, CROSSY_PLAYER_LEFT);
    bool         can_right = can_go_direction(map, player, CROSSY_PLAYER_RIGHT);
    bool         can_up    = can_go_direction(map, player, CROSSY_PLAYER_UP);
    bool         can_down  = can_go_direction(map, player, CROSSY_PLAYER_DOWN);
    if (can_up) {
        return CROSSY_PLAYER_UP;
    }
    if (position <= center && can_left) {
        return CROSSY_PLAYER_LEFT;
    }
    if (position > center && can_right) {
        return CROSSY_PLAYER_RIGHT;
    }
    if (can_left) {
        return CROSSY_PLAYER_LEFT;
    }
    if (can_right) {
        return CROSSY_PLAYER_RIGHT;
    }
    if (safe(map, player)) {
        return CROSSY_PLAYER_NO_MOVE;
    }
    if (can_down) {
        return CROSSY_PLAYER_DOWN;
    }
    return CROSSY_PLAYER_UP;
}

void ai_plays(void) {
    size_t                window    = 12;
    size_t                line_size = 8;
    CrossyMap            *map       = Crossy.create_map(window, line_size);
    CrossyPlayer         *ai        = Crossy.create_player(map);
    CrossyPlayerDirection dir;
    while (!Crossy.colliding(map, ai)) {
        dir = choose_direction(map, ai);
        Crossy.move_player(map, ai, dir);
        printf("AI at line %u, position %u\n", ai->current_line,
               ai->current_position);
    }
    Crossy.destroy_player(ai);
    Crossy.destroy_map(map);
}

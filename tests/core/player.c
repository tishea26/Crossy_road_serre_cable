#include <stdbool.h>
#include <stddef.h>

#include "core/map.h"
#include "core/player.h"
#include "snow/snow.h"

describe(player) {
    it("should create and destroy player") {
        // Create a map for the player
        size_t     window    = 5;
        size_t     line_size = 10;
        CrossyMap *map       = crossy_create_map(window, line_size);

        // Create a player
        CrossyPlayer *player = crossy_create_player(map);

        // Verify player properties
        assertneq(player, NULL);
        asserteq(player->current_line, 0); // Should start at the first line
        asserteq(player->current_position,
                 line_size / 2);    // Should start in the middle
        asserteq(player->score, 0); // Initial score should be 0

        // Clean up
        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle null player in destroy function") {
        // Verify that destroying a NULL player doesn't crash
        crossy_destroy_player(NULL);
    }

    it("should move player in all directions") {
        // Create map and player
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Empty the map
        for (size_t i = 0; i < map->window_size; i++) {
            for (size_t j = 0; j < map->line_size; j++) {
                map->lines[i].current_state[j] = false;
            }
        }

        // Store initial position
        size_t init_line = player->current_line;
        size_t init_pos  = player->current_position;

        // Test moving up
        crossy_move_player(map, player, CROSSY_PLAYER_UP);
        asserteq(player->current_line, init_line + 1);
        asserteq(player->current_position, init_pos);
        asserteq(player->score, 1); // Score increases when moving up

        // Test moving down
        size_t current_line = player->current_line;
        crossy_move_player(map, player, CROSSY_PLAYER_DOWN);
        asserteq(player->current_line, current_line - 1);
        asserteq(player->current_position, init_pos);
        asserteq(player->score, 1); // Score doesn't change when moving down

        // Test moving left
        size_t current_pos = player->current_position;
        crossy_move_player(map, player, CROSSY_PLAYER_LEFT);
        asserteq(player->current_line, init_line);
        asserteq(player->current_position, current_pos - 1);

        // Test moving right
        current_pos = player->current_position;
        crossy_move_player(map, player, CROSSY_PLAYER_RIGHT);
        asserteq(player->current_line, init_line);
        asserteq(player->current_position, current_pos + 1);

        // Test no move
        current_line = player->current_line;
        current_pos  = player->current_position;
        crossy_move_player(map, player, CROSSY_PLAYER_NO_MOVE);
        asserteq(player->current_line, current_line);
        asserteq(player->current_position, current_pos);

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle boundary conditions when moving") {
        // Create map and player
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Test moving down from line 0 (should be prevented)
        player->current_line = 0;
        crossy_move_player(map, player, CROSSY_PLAYER_DOWN);
        asserteq(player->current_line, 0); // Should not change

        // Test moving up to beyond window (should be prevented)
        player->current_line = window - 1;
        crossy_move_player(map, player, CROSSY_PLAYER_UP);
        asserteq(player->current_line, window - 1); // Should not change

        // Test moving left from position 0 (should be prevented)
        player->current_position = 0;
        crossy_move_player(map, player, CROSSY_PLAYER_LEFT);
        asserteq(player->current_position, 0); // Should not change

        // Test moving right from rightmost position (should be prevented)
        player->current_position = line_size - 1;
        crossy_move_player(map, player, CROSSY_PLAYER_RIGHT);
        asserteq(player->current_position, line_size - 1); // Should not change

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should detect collisions correctly") {
        // Create map and player
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Set up a regular obstacle line
        map->lines[player->current_line].type = CROSSY_CAR;

        // No obstacle at player position
        map->lines[player->current_line]
            .current_state[player->current_position] = false;
        asserteq(crossy_colliding(map, player), false);

        // Obstacle at player position
        map->lines[player->current_line]
            .current_state[player->current_position] = true;
        asserteq(crossy_colliding(map, player), true);

        // Test inverted obstacle (log/turtle)
        map->lines[player->current_line].type = CROSSY_LOG;

        // No obstacle at player position (should be collision with inverted)
        map->lines[player->current_line]
            .current_state[player->current_position] = false;
        asserteq(crossy_colliding(map, player), true);

        // Obstacle at player position (should be safe with inverted)
        map->lines[player->current_line]
            .current_state[player->current_position] = true;
        asserteq(crossy_colliding(map, player), false);

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle null parameters") {
        // Create map and player
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Test null map
        crossy_colliding(NULL, player);

        // Test null player
        crossy_colliding(map, NULL);

        // Test moving with null map
        crossy_move_player(NULL, player, CROSSY_PLAYER_UP);

        // Test moving with null player
        crossy_move_player(map, NULL, CROSSY_PLAYER_UP);

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }
}

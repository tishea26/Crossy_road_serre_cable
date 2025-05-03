#include <stdbool.h>

#include "core/map.h"
#include "core/player.h"
#include "snow/snow.h"

describe(map) {
    it("should create and destroy map") {
        // Create a map
        size_t     window    = 10;
        size_t     line_size = 20;
        CrossyMap *map       = crossy_create_map(window, line_size);

        // Verify map properties
        assertneq(map, NULL);
        asserteq(map->window_size, window);
        asserteq(map->line_size, line_size);
        assertneq(map->lines, NULL);

        // Check that all lines are initialized
        for (size_t i = 0; i < map->window_size; i++) {
            assertneq(map->lines[i].current_state, NULL);
        }

        // Destroy the map and ensure no memory leaks
        // (leaving this to asan or valgrind)
        crossy_destroy_map(map);
    }

    it("should create map with minimum parameters") {
        // Test with minimal values
        size_t     window    = 1;
        size_t     line_size = 1;
        CrossyMap *map       = crossy_create_map(window, line_size);

        assertneq(map, NULL);
        asserteq(map->window_size, window);
        asserteq(map->line_size, line_size);

        crossy_destroy_map(map);
    }

    it("should handle null map in destroy function") {
        // Verify that destroying a NULL map doesn't crash
        crossy_destroy_map(NULL);
    }

    it("should slide window correctly") {
        // Create a test map
        size_t     window    = 5;
        size_t     line_size = 10;
        CrossyMap *map       = crossy_create_map(window, line_size);

        // Store original first line type for comparison
        CrossyObstacleType original_types[window];
        for (size_t i = 0; i < window; i++) {
            original_types[i] = map->lines[i].type;
        }

        // Slide window and verify that lines have shifted
        crossy_slide_window(map);
        bool any_change = false;
        for (size_t i = 0; i < 3; i++) {
            if (map->lines[i].type == original_types[4]) {
                any_change = true;
                break;
            }
        }
        asserteq(any_change, true);
        // New line should be initialized
        assertneq(map->lines[window - 1].current_state, NULL);

        crossy_destroy_map(map);
    }

    it("should move obstacles correctly") {
        size_t     window    = 5;
        size_t     line_size = 10;
        CrossyMap *map       = crossy_create_map(window, line_size);

        // Create a player for testing
        CrossyPlayer *player = crossy_create_player(map);

        // Set up a specific line with stationary obstacles
        size_t test_line           = 2;
        map->lines[test_line].type = CROSSY_STONE; // Stationary obstacle

        // Set some obstacles in the line
        for (size_t i = 0; i < line_size; i++) {
            map->lines[test_line].current_state[i] =
                (i % 3 == 0); // Every third position has an obstacle
        }

        // Capture the initial state
        bool initial_state[line_size];
        for (size_t i = 0; i < line_size; i++) {
            initial_state[i] = map->lines[test_line].current_state[i];
        }

        // Move obstacles
        crossy_move_obstacles(map, player);

        // For stationary obstacles, the state should remain unchanged
        for (size_t i = 0; i < line_size; i++) {
            asserteq(map->lines[test_line].current_state[i], initial_state[i]);
        }

        // Clean up
        crossy_destroy_player(player);
        crossy_destroy_map(map);

        // Set up a moving obstacle
        map    = crossy_create_map(window, line_size);
        player = crossy_create_player(map);

        // Set the test line to a moving obstacle
        test_line                  = 1;
        map->lines[test_line].type = CROSSY_LOG; // Moving obstacle
        for (size_t i = 0; i < line_size; i++) {
            map->lines[test_line].current_state[i] =
                (i % 3 == 0); // Every third position has an obstacle
        }

        // Move obstacles and check that something has changed
        bool before_state[line_size];
        for (size_t i = 0; i < line_size; i++) {
            before_state[i] = map->lines[test_line].current_state[i];
        }

        crossy_move_obstacles(map, player);

        // For moving obstacles, looking for any position change
        bool any_change = false;
        for (size_t i = 0; i < line_size; i++) {
            if (map->lines[test_line].current_state[i] != before_state[i]) {
                any_change = true;
                break;
            }
        }

        asserteq(any_change, true);

        crossy_destroy_player(player);
        crossy_destroy_map(map);
    }

    it("should handle obstacles moving player out of bounds") {
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Move player to a line with moving obstacles
        map->lines[player->current_line].type = CROSSY_LOG;
        for (size_t i = 0; i < line_size; i++) {
            map->lines[player->current_line].current_state[i] =
                (i % 3 == 0); // Every third position has an obstacle
        }

        // Position player at edge of map based on obstacle direction
        CrossyObstacle obstacle =
            crossy_type_to_obstacle(map->lines[player->current_line].type);
        if (obstacle.direction == CROSSY_MOVE_LEFT) {
            player->current_position = 0; // Left edge
        } else {
            player->current_position = line_size - 1; // Right edge
        }

        // Make sure player is on an obstacle
        map->lines[player->current_line]
            .current_state[player->current_position] = true;

        // Move obstacles - this should push player out of bounds
        bool result = crossy_move_obstacles(map, player);

        // Verify player is moved or marked as out of bounds
        asserteq(result, true);

        crossy_destroy_player(player);
        crossy_destroy_map(map);
    }
}

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "core/map.h"
#include "core/player.h"
#include "snow/snow.h"

describe(map) {
    it("should create and destroy map") {
        // Create a map
        size_t     window_size = 10;
        size_t     line_size   = 20;
        CrossyMap *map         = crossy_create_map(window_size, line_size);

        // Verify map properties
        assertneq(map, NULL);
        asserteq(map->window_size, window_size);
        asserteq(map->line_size, line_size);
        assertneq(map->lines, NULL);

        // Check that all lines are initialized
        for (size_t i = 0; i < map->window_size + CROSSY_MAX_BATCH_SIZE; i++) {
            assertneq(map->lines[i].current_state, NULL);
        }

        asserteq(map->tick, 0);
        assert(map->max_tick > 0);

        // Destroy the map and ensure no memory leaks
        // (leaving this to asan or valgrind)
        crossy_destroy_map(map);
        map = NULL; // Avoid dangling pointer
    }

    it("should create map with minimum parameters") {
        // Test with minimal values
        size_t     window    = 1;
        size_t     line_size = 1;
        CrossyMap *map       = crossy_create_map(window, line_size);

        assertneq(map, NULL);
        asserteq(map->window_size, window);
        asserteq(map->line_size, line_size);

        assertneq(map->lines, NULL);

        for (size_t i = 0; i < window + 1; i++) {
            assertneq(map->lines[i].current_state, NULL);
        }

        crossy_destroy_map(map);
        map = NULL; // Avoid dangling pointer
    }

    it("should handle null map in destroy function") {
        // Verify that destroying a NULL map doesn't crash
        crossy_destroy_map(NULL);
    }

    it("should slide window correctly") {
        // Create a test map
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);
        player->current_line    = 2;

        // Store original line types for comparison
        CrossyObstacleType original_types[window + map->remaining_lines];
        for (size_t i = 0; i < window + map->remaining_lines; i++) {
            original_types[i] = map->lines[i].type;
        }

        size_t original_remaining = map->remaining_lines;

        // Slide window and verify that lines have shifted
        crossy_slide_window(map, player);

        // Verify the lines shifted correctly (line 1 becomes line 0, etc.)
        for (size_t i = 0; i < window + map->remaining_lines - 1; i++) {
            asserteq(map->lines[i].type, original_types[i + 1]);
        }

        // Check remaining_lines was decremented
        if (original_remaining > 1) {
            asserteq(map->remaining_lines, original_remaining - 1);
        } else {
            // If we generated a new batch, remaining_lines should be > 0
            assert(map->remaining_lines > 0);
        }

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL; // Avoid dangling pointer
    }
s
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

        // Reset tick to ensure movement happens
        map->tick = 0;

        // Move obstacles
        crossy_move_obstacles(map, player);

        // For stationary obstacles, the state should remain unchanged
        for (size_t i = 0; i < line_size; i++) {
            asserteq(map->lines[test_line].current_state[i], initial_state[i]);
        }

        // Clean up
        crossy_destroy_map(map);
        map = NULL; // Avoid dangling pointer
        crossy_destroy_player(player);
        player = NULL;

        // Test with moving obstacles
        map    = crossy_create_map(window, line_size);
        player = crossy_create_player(map);

        // Set the test line to a moving obstacle
        test_line                  = 1;
        map->lines[test_line].type = CROSSY_LOG; // Moving obstacle

        // Reset the current state
        for (size_t i = 0; i < line_size; i++) {
            map->lines[test_line].current_state[i] = false;
        }

        // Setting test obstacles
        map->lines[test_line].current_state[2] = true;
        map->lines[test_line].current_state[5] = true;

        CrossyObstacle obstacle =
            crossy_type_to_obstacle(map->lines[test_line].type);
        CrossyObstacleMovement direction = obstacle.direction;

        // Reset tick to ensure movement happens
        map->tick = 0;

        // Move obstacles
        crossy_move_obstacles(map, player);

        // Verify obstacles moved in the correct direction
        switch (direction) {
            case CROSSY_MOVE_LEFT:
                asserteq(map->lines[test_line].current_state[1],
                         true); // Was at 2
                asserteq(map->lines[test_line].current_state[4],
                         true); // Was at 5
                asserteq(map->lines[test_line].current_state[2], false);
                asserteq(map->lines[test_line].current_state[5], false);
                break;
            case CROSSY_MOVE_RIGHT:
                asserteq(map->lines[test_line].current_state[3],
                         true); // Was at 2
                asserteq(map->lines[test_line].current_state[6],
                         true); // Was at 5
                asserteq(map->lines[test_line].current_state[2], false);
                asserteq(map->lines[test_line].current_state[5], false);
            default:
                break;
        }
        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle obstacles moving player") {
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        // Position player on line 2
        player->current_line     = 2;
        player->current_position = 5;

        // Set the line to a moving obstacle type
        map->lines[player->current_line].type = CROSSY_LOG;

        // Clear the current state and place an obstacle under the player
        for (size_t i = 0; i < line_size; i++) {
            map->lines[player->current_line].current_state[i] = false;
        }
        map->lines[player->current_line]
            .current_state[player->current_position] = true;

        CrossyObstacle obstacle =
            crossy_type_to_obstacle(map->lines[player->current_line].type);
        CrossyObstacleMovement direction = obstacle.direction;

        // Reset tick to ensure movement happens
        map->tick = 0;

        // Move obstacles
        bool result = crossy_move_obstacles(map, player);

        // Check result is not true (player should stay in bounds)
        asserteq(result, false);

        // Verify player moved with the obstacle
        if (direction == CROSSY_MOVE_LEFT && player->current_position > 0) {
            asserteq(player->current_position, 4); // Moved left from 5 to 4
        } else if (direction == CROSSY_MOVE_RIGHT &&
                   player->current_position < line_size - 1) {
            asserteq(player->current_position, 6); // Moved right from 5 to 6
        }

        // Clean up in the correct order
        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle obstacles moving player out of bounds") {
        size_t        window    = 5;
        size_t        line_size = 10;
        CrossyMap    *map       = crossy_create_map(window, line_size);
        CrossyPlayer *player    = crossy_create_player(map);

        player->current_line                  = 2;
        map->lines[player->current_line].type = CROSSY_LOG;

        // Clear
        for (size_t i = 0; i < line_size; i++) {
            map->lines[player->current_line].current_state[i] = false;
        }

        // Get obstacle direction
        CrossyObstacle obstacle =
            crossy_type_to_obstacle(map->lines[player->current_line].type);

        // Position player at edge of map based on obstacle direction
        // & set an obstacle under the player
        if (obstacle.direction == CROSSY_MOVE_LEFT) {
            player->current_position                          = 0; // Left
            map->lines[player->current_line].current_state[0] = true;
        } else {
            player->current_position = line_size - 1; // Right
            map->lines[player->current_line].current_state[line_size - 1] =
                true;
        }

        // Reset tick to ensure movement happens
        map->tick = 0;

        // Move obstacles - this should push player out of bounds
        bool result = crossy_move_obstacles(map, player);

        // Verify player is marked as out of bounds
        asserteq(result, true);

        crossy_destroy_player(player);
        player = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should copy map correctly") {
        size_t     window    = 5;
        size_t     line_size = 10;
        CrossyMap *map       = crossy_create_map(window, line_size);

        // Create some specific state to test
        map->lines[2].type             = CROSSY_LOG;
        map->lines[2].current_state[3] = true;
        map->lines[2].current_state[7] = true;

        // Copy the map
        CrossyMap *copy = crossy_copy_map(map);

        assertneq(copy, NULL);
        asserteq(copy->window_size, map->window_size);
        asserteq(copy->remaining_lines, map->remaining_lines);
        asserteq(copy->line_size, map->line_size);

        for (size_t i = 0; i < window; i++) {
            asserteq(copy->lines[i].type, map->lines[i].type);
        }

        asserteq(copy->lines[2].type, CROSSY_LOG);
        asserteq(copy->lines[2].current_state[3], true);
        asserteq(copy->lines[2].current_state[7], true);

        // Verify modifying the copy doesn't affect the original
        copy->lines[2].current_state[3] = false;
        asserteq(map->lines[2].current_state[3], true);
        asserteq(copy->lines[2].current_state[3], false);

        crossy_destroy_map(copy);
        copy = NULL;
        crossy_destroy_map(map);
        map = NULL;
    }

    it("should handle null map in copy function") {
        CrossyMap *copy = crossy_copy_map(NULL);
        asserteq(copy, NULL);
    }
}

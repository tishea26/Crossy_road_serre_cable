#include "core/obstacle.h"
#include <snow/snow.h>

describe(obstacle) {
    it("should generate random obstacle types") {
        // Checking for 100 random types
        for (int i = 0; i < 100; i++) {
            CrossyObstacleType type = crossy_random_obstacle_type();
            // Check that the type is within valid range
            assert(type >= CROSSY_STONE && type <= CROSSY_TURTLE);
        }
    };

    it("should convert obstacle types to obstacle properties") {
        // Test each obstacle type
        CrossyObstacle stone = crossy_type_to_obstacle(CROSSY_STONE);
        asserteq(stone.type, CROSSY_STONE);
        asserteq(stone.fixed, true);
        asserteq(stone.tick_interval, 0);
        asserteq(stone.inverted, false);
        asserteq(stone.blocking, true);

        CrossyObstacle car = crossy_type_to_obstacle(CROSSY_CAR);
        asserteq(car.type, CROSSY_CAR);
        asserteq(car.fixed, false);
        assert(car.tick_interval > 0);
        asserteq(car.inverted, false);
        asserteq(car.blocking, false);

        CrossyObstacle truck = crossy_type_to_obstacle(CROSSY_TRUCK);
        asserteq(truck.type, CROSSY_TRUCK);
        asserteq(truck.fixed, false);
        assert(truck.tick_interval > 0);
        asserteq(truck.inverted, false);
        asserteq(truck.blocking, false);

        CrossyObstacle log = crossy_type_to_obstacle(CROSSY_LOG);
        asserteq(log.type, CROSSY_LOG);
        asserteq(log.fixed, false);
        assert(log.tick_interval > 0);
        asserteq(log.inverted, true);
        asserteq(log.blocking, false);

        CrossyObstacle turtle = crossy_type_to_obstacle(CROSSY_TURTLE);
        asserteq(turtle.type, CROSSY_TURTLE);
        asserteq(turtle.fixed, false);
        assert(turtle.tick_interval > 0);
        asserteq(turtle.inverted, true);
        asserteq(turtle.blocking, false);
    };

    it("should handle invalid obstacle types") {
        // Test with an invalid type (out of bounds)
        CrossyObstacleType invalid_type = 99;
        CrossyObstacle     invalid      = crossy_type_to_obstacle(invalid_type);

        // Verify that it returns a default value equivalent to CROSSY_STONE
        asserteq(invalid.fixed, true);
        asserteq(invalid.tick_interval, 0);
        asserteq(invalid.blocking, true);
    };
}

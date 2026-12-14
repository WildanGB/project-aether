// This is the test file I used during development of the game
// Initially I planned to develop using TDD, but due to time constraints I only wrote tests for new and error prone features
// Some tests were removed as the codebase evolved and the undermining logic was refactored
// Some of these remaining tests also may not pass anymore as the codebase evolved

#include "catch_amalgamated.hpp"
#include "utilities.h"
#include "aether.h"
#include <fstream>

/**
 * Tests game initialization
 * 
 */
TEST_CASE("Game Initialization")
{
    game_data game = new_game(10, 10);
    REQUIRE(game.map.width == 10);
    REQUIRE(game.map.tiles[0][0].kind == LAND);
    REQUIRE(game.score == 0);
}

/**
 * Tests miner logic for item generation
 * 
 */
TEST_CASE("Miner Logic - Generation")
{
    game_data game = new_game(5, 5);
    place_structure(game, 0, 0, MINER);
    
    // Tick 1: Generate
    update_simulation(game);
    
    REQUIRE(game.map.tiles[0][0].has_item == true);
    REQUIRE(game.map.tiles[0][0].item_symbol == 'o');
}

/**
 * Tests belt logic for item movement
 * 
 */
TEST_CASE("Belt Logic - Movement")
{
    game_data game = new_game(5, 5);
    place_structure(game, 0, 0, BELT);
    place_structure(game, 1, 0, BELT);
    
    // Manually place item for testing
    game.map.tiles[0][0].has_item = true;
    game.map.tiles[0][0].item_symbol = 'o';
    
    // Tick 1: Move 0 to 1
    update_simulation(game);
    
    REQUIRE(game.map.tiles[0][0].has_item == false); // Moved away
    REQUIRE(game.map.tiles[0][1].has_item == true);  // Arrived
}

/**
 * Test GUI logic for mouse clicks
 * 
 */
TEST_CASE("GUI Coordinate Conversion")
{
    // Scenario: Tiles are 64 pixels wide
    int tile_size = 64;

    SECTION("Clicking Top-Left corner")
    {
        // 10px, 10px should be tile 0,0
        int grid_x = pixel_to_grid(10, tile_size);
        int grid_y = pixel_to_grid(10, tile_size);
        
        REQUIRE(grid_x == 0);
        REQUIRE(grid_y == 0);
    }

    SECTION("Clicking inside (2, 2)")
    {
        // 2 * 64 = 128. So 150px should be inside index 2
        int grid_x = pixel_to_grid(150, tile_size);
        int grid_y = pixel_to_grid(150, tile_size);

        REQUIRE(grid_x == 2);
        REQUIRE(grid_y == 2);
    }
    
    SECTION("Clicking outside the grid")
    {
        // Negative clicks should return negative
        REQUIRE(pixel_to_grid(-5, tile_size) < 0);
    }
}


/**
 * Tests file I/O system for saving and loading game state
 * 
 */
TEST_CASE("File I/O System")
{
    // Setup a game state
    game_data original = new_game(10, 10);
    
    // Modify stats
    original.money = 999;
    original.score = 500;
    original.game_time_seconds = 120;
    original.core_temperature = 55.5;
    
    // Modify grid
    original.map.tiles[2][2].kind = MINER;
    original.map.tiles[2][2].dir = NORTH;
    original.map.tiles[2][2].terrain = RICH_VEIN;
    
    original.map.tiles[3][3].kind = BELT;
    original.map.tiles[3][3].dir = WEST;
    
    SECTION("Save and Load Integration Test")
    {
        string filename = "test_save.csv";
        
        // Save
        save_game(original, filename);
        
        // Check if file exists
        std::ifstream f(filename);
        REQUIRE(f.good());
        f.close();
        
        // Load
        game_data loaded = load_game(filename);
        
        // Verify Stats
        REQUIRE(loaded.money == 999);
        REQUIRE(loaded.score == 500);
        REQUIRE(loaded.core_temperature == Catch::Approx(55.5));
        REQUIRE(loaded.map.width == 10);
        
        // Verify Grid
        REQUIRE(loaded.map.tiles[2][2].kind == MINER);
        REQUIRE(loaded.map.tiles[2][2].dir == NORTH);
        REQUIRE(loaded.map.tiles[2][2].terrain == RICH_VEIN);
        
        REQUIRE(loaded.map.tiles[3][3].kind == BELT);
        REQUIRE(loaded.map.tiles[3][3].dir == WEST);
        
        std::remove(filename.c_str()); // Returns pointer and deletes the file
    }
    
    SECTION("Loading Non-Existent File")
    {
        game_data default_game = load_game("ghost_file.csv");
        // Should return default 12x9 map
        REQUIRE(default_game.map.width == 12);
        REQUIRE(default_game.map.height == 9);
        REQUIRE(default_game.money == 100); 
    }
}

/**
 * Tests that audio logic triggers correctly based on game events
 * 
 */
TEST_CASE("Audio Logic Triggers")
{
    game_data game = new_game(5, 5);
    
    SECTION("Movement Sound Trigger")
    {
        // Setup belt moving item
        game.map.tiles[2][2].kind = BELT;
        game.map.tiles[2][2].dir = EAST;
        game.map.tiles[2][2].has_item = true; 
        
        game.map.tiles[2][3].kind = BELT; 
        game.map.tiles[2][3].has_item = false; 
        
        simulation_report report = update_simulation(game);
        
        REQUIRE(report.items_moved == true);
    }
    
    SECTION("Eating Sound Trigger")
    {
        // Add item to buffer using the correct function
        linked_list_add(game.core_buffer, 'O');
        
        simulation_report report = update_simulation(game);
        
        REQUIRE(report.core_consumed == true);
    }
    
    SECTION("Explosion Trigger")
    {
        game.core_temperature = 100.0;
        
        simulation_report report = update_simulation(game);
        
        REQUIRE(report.explosion_occurred == true);
        REQUIRE(game.core_overheated == true);
    }
}
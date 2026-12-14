#ifndef AETHER_H
#define AETHER_H

#include <string>
#include <vector>
#include "LinkedList.cpp"
#include <fstream>

using std::ifstream;
using std::ofstream;
using std::string;
using std::vector;

/**
 * Terrain types for every tile
 * NORMAL: Buildable grass
 * RICH_VEIN: Mineable ore patch
 * OBSTACLE: Unbuildable bedrock
 */
enum terrain_kind
{
    NORMAL,
    RICH_VEIN,
    OBSTACLE
};

/**
 * Tile kinds in the Aether game
 * LAND: Empty land
 * MINER: Produces items
 * BELT: Moves items
 * CORE: Consumes items for score
 */
enum tile_kind
{
    LAND,
    MINER,
    BELT,
    CORE
};

/**
 * Directions for tiles that need it
 *
 */
enum direction
{
    NORTH,
    EAST,
    SOUTH,
    WEST
};

/**
 * Data for a single tile on the map
 * kind: What type of tile it is
 * dir: Direction the tile is facing
 * has_item: Does this tile currently hold an item
 * item_symbol: Character representing the item on this tile
 * terrain: what type of terrain is the tile on
 */
struct tile_data
{
    tile_kind kind;
    direction dir;
    bool has_item;
    char item_symbol;
    terrain_kind terrain;
    bool updated_this_tick; // Prevents an item from moving twice
};

/**
 * Data for the game map
 * width: Width of the map in tiles
 * height: Height of the map in tiles
 * tiles: 2D grid of tiles as a Dynamic Grid
 */
struct map_data
{
    int width;
    int height;
    vector<vector<tile_data>> tiles;
};

/**
 * Overall game data
 * map: The game map
 * score: The player's current score
 * money: The player's current money
 * core_buffer: Linked list buffer for core processing queue
 * core_temperature: Current temperature of the core
 * core_overheated: Is the core currently overheated
 * overhead_warning_timer: Text countdown timer
 * game_time_seconds: Total playtime
 * high_score: Best score ever recorded
 */
struct game_data
{
    map_data map;
    int score;
    int money;
    linked_list<char> *core_buffer;
    double core_temperature;
    bool core_overheated;
    int overhead_warning_timer; 
    long game_time_seconds;     
    int high_score;             
};

/**
 * Report structure for simulation updates
 * items_moved: Whether any items moved this tick
 * core_consumed: Whether the core consumed an ore this tick
 * explosion_occurred: Whether the core exploded this tick
 */
struct simulation_report
{
    bool items_moved;
    bool core_consumed;
    bool explosion_occurred;
};

// Function Declarations
/**
 * Create a new game with specified width and height
 *
 * @param width
 * @param height
 * @return game_data
 */
game_data new_game(int width, int height);

/**
 * Place a structure of given kind at (x, y) on the map
 *
 * @param game
 * @param x
 * @param y
 * @param kind
 */
void place_structure(game_data &game, int x, int y, tile_kind kind, direction dir = EAST);

/**
 * Update the simulation by one tick
 *
 * @param game
 * @return simulation_report
 */
simulation_report update_simulation(game_data &game);

/**
 * Convert a tile to its string representation for terminal display
 *
 * @param tile
 * @return string
 */
string tile_to_string(const tile_data &tile);

/**
 * Save the current game state to a file
 *
 * @param game
 * @param filename
 */
void save_game(const game_data &game, string filename);

/**
 * Load a game state from a file
 *
 * @param filename
 * @return game_data
 */
game_data load_game(string filename);

/**
 * Check and save high score to file
 *
 * @param game
 */
void check_and_save_highscore(game_data &game);

#endif
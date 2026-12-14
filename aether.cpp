// File containing core game logic for Aether
#include "aether.h"
#include "utilities.h"
#include <fstream>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::vector;

game_data new_game(int width, int height)
{
    // Initializing
    game_data game;
    game.map.width = width;
    game.map.height = height;
    game.score = 0;
    game.money = 100;
    game.overhead_warning_timer = 0;
    game.game_time_seconds = 0;

    // Load high score
    game.high_score = 0;
    check_and_save_highscore(game);

    // Create rows
    game.map.tiles.resize(height);

    // Create columns for each row
    for (int r = 0; r < height; r++)
    {
        game.map.tiles[r].resize(width);
    }

    // --- PROCEDURAL GENERATION ALGORITHM ---
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Initialize tiles to default
            game.map.tiles[y][x].kind = LAND;
            game.map.tiles[y][x].dir = EAST;
            game.map.tiles[y][x].has_item = false;
            game.map.tiles[y][x].item_symbol = ' ';

            // Random terrain generation
            int roll = rnd(100);
            if (roll < 10) // 10% Chance of Rock
            {
                game.map.tiles[y][x].terrain = OBSTACLE;
            }
            else if (roll > 85) // 15% Chance of Ore
            {
                game.map.tiles[y][x].terrain = RICH_VEIN;
            }
            else
            {
                game.map.tiles[y][x].terrain = NORMAL;
            }
        }
    }
    // --- END PROCEDURAL GENERATION ---

    // Initialize other game data
    game.core_buffer = new_linked_list<char>();
    game.core_temperature = 0.0;
    game.core_overheated = false;
    return game;
}

void place_structure(game_data &game, int x, int y, tile_kind kind, direction dir)
{
    // Bounds check
    if (x < 0 || x >= game.map.width || y < 0 || y >= game.map.height)
        return;

    tile_data &tile = game.map.tiles[y][x];

    // Deleting tile logic
    // If the user selects Land as the tool, they want to clear the tile
    if (kind == LAND)
    {
        // Only delete if there's something there
        if (tile.kind != LAND)
        {
            tile.kind = LAND;
            tile.has_item = false;
            tile.item_symbol = ' ';
        }
        return;
    }

    // --- TERRAIN CONSTRAINT LOGIC ---

    // Cant build ANYTHING on Bedrock
    if (tile.terrain == OBSTACLE)
    {
        return; // Blocked
    }

    // Miners MUST be on Rich Veins
    if (kind == MINER && tile.terrain != RICH_VEIN)
    {
        return; // Also blocked
    }

    // --- END TERRAIN CONSTRAINT ---

    // --- Building logic (mutually exclusive with delete) ---

    // If occupied, don't build
    if (tile.kind != LAND)
        return;

    // Cost check
    int cost = 0;
    if (kind == MINER)
        cost = 50;
    if (kind == BELT)
        cost = 10;
    if (kind == CORE)
        cost = 0;

    if ((game.money >= cost) && (kind != CORE)) // Core is free
    {
        game.money -= cost;
        tile.kind = kind;
        tile.dir = dir;

        // Reset item state only if it's a new placement
        tile.has_item = false;
        tile.item_symbol = ' ';
    }
    // Special case for core to be placed when in debt
    else if (kind == CORE)
    {
        tile.kind = kind;
        tile.dir = dir;

        // Reset item state only if it's a new placement
        tile.has_item = false;
        tile.item_symbol = ' ';
    }
}

/**
 * Update Miner Logic
 *
 * @param game
 * @param x
 * @param y
 */
void update_miner(game_data &game, int x, int y)
{
    // Ref used to modify the original tile instead of creating copy
    tile_data &current = game.map.tiles[y][x];

    // Create item. If empty, make an ore
    if (current.has_item == false)
    {
        current.has_item = true;
        current.item_symbol = 'o';
    }
    // Move ore. If full, try to push East
    else
    {
        int target_x = x + 1;
        // Check if East neighbor exists in bounds
        if (target_x < game.map.width)
        {
            tile_data &neighbor = game.map.tiles[y][target_x];

            // Only move if neighbor is empty
            if (neighbor.has_item == false)
            {
                neighbor.has_item = true;
                neighbor.item_symbol = current.item_symbol;

                // Clear old item
                current.has_item = false;
                current.item_symbol = ' ';
            }
        }
    }
}

/**
 * Update Belt Logic
 *
 * @param game
 * @param x
 * @param y
 */
void update_belt(game_data &game, int x, int y)
{
    tile_data &current = game.map.tiles[y][x];

    // Only move if we have an item
    if (current.has_item)
    {
        // Directional movement
        // Calculate target based on direction
        int target_x = x;
        int target_y = y;

        switch (current.dir)
        {
            case NORTH:
                target_y--;
                break;
            case SOUTH:
                target_y++;
                break;
            case EAST:
                target_x++;
                break;
            case WEST:
                target_x--;
                break;
        }

        // Check bounds (to not fall off the map)
        if (target_x >= 0 && target_x < game.map.width && target_y >= 0 && target_y < game.map.height)
        {
            tile_data &neighbor = game.map.tiles[target_y][target_x];

            // Move the item (Only if neighbor is empty)
            if (neighbor.has_item == false)
            {
                neighbor.has_item = true;
                neighbor.item_symbol = current.item_symbol;

                current.has_item = false;
                current.item_symbol = ' ';
            }
        }
    }
}

/**
 * Update Core Logic
 *
 * @param game
 * @param x
 * @param y
 */
void update_core(game_data &game, int x, int y)
{
    tile_data &current = game.map.tiles[y][x];

    // Checking if an item is present
    if (current.has_item)
    {
        linked_list_add(game.core_buffer, current.item_symbol); // Linked list buffer
        current.has_item = false;                               // Delete the item (Consumed by core)
        current.item_symbol = ' ';
    }
}

simulation_report update_simulation(game_data &game)
{
    simulation_report report = {false, false, false}; // List initialization very quickly

    // Simulation Loop
    for (int y = 0; y < game.map.height; y++)
    {
        for (int x = game.map.width - 1; x >= 0; x--)
        {
            switch (game.map.tiles[y][x].kind)
            {
            case MINER:
                update_miner(game, x, y);
                break;
            case BELT:
                update_belt(game, x, y);
                break;
            case CORE:
                update_core(game, x, y);
                break;
            default:
                break;
            }
        }
    }

    // --- OVERHEAT LOGIC ---

    // If buffer is clogging up (more than 4 ores), start heating up
    int buffer_count = 0;
    node<char> *curr = game.core_buffer->first;
    while (curr != nullptr)
    {
        buffer_count++;
        curr = curr->next;
    }

    if (buffer_count > 4)
    {
        game.core_temperature += 4.0; // Heat up quickly
    }
    else
    {
        game.core_temperature -= 3.0; // Cool down slowly
    }

    // Clamp temp between 0 and 100
    if (game.core_temperature < 0)
        game.core_temperature = 0;
    if (game.core_temperature > 100)
        game.core_temperature = 100;

    // Explosion check
    if (game.core_temperature >= 100)
    {
        report.explosion_occurred = true;
        game.core_overheated = true;
        game.overhead_warning_timer = 3; // Show text for 3 ticks (3 seconds)
        game.core_temperature = 0;       // Reset temp so it doesnt explode instantly again

        // Destroy the Core (Find it and set to Land)
        bool explosion_happened = false;
        for (int y = 0; y < game.map.height; y++)
        {
            for (int x = 0; x < game.map.width; x++)
            {
                if (game.map.tiles[y][x].kind == CORE)
                {
                    game.map.tiles[y][x].kind = LAND; // Blasted
                    explosion_happened = true;
                }
            }
        }
        // Clear buffer when core explodes
        while (game.core_buffer->first != nullptr)
            remove_node(game.core_buffer, game.core_buffer->first);
        if (explosion_happened)
        {
            game.money -= 500; // Heavy fine
        }
    }
    // Timer for warning text
    if (game.overhead_warning_timer > 0)
    {
        game.overhead_warning_timer--;
    }
    else
    {
        game.core_overheated = false; // Hide text
    }
    // --- END OVERHEAT LOGIC ---

    // Artificial Processing Delay for buffering items
    static int tick_counter = 0;  // Neat trick to only run once
    tick_counter++;

    // Only process items every 3rd tick
    // This forces items to wait in the Linked List buffer
    if (tick_counter % 3 == 0)
    {
        if (game.core_buffer->first != nullptr)
        {
            node<char> *head_node = game.core_buffer->first;

            game.score += 10;
            game.money += 15;

            remove_node(game.core_buffer, head_node);
            report.core_consumed = true; // Flag for sound effect
        }
    }

    // Game timer
    game.game_time_seconds++;

    // Updating high score if beaten
    if (game.score > game.high_score)
    {
        game.high_score = game.score;
        check_and_save_highscore(game);
    }
    return report;
}

string tile_to_string(const tile_data &tile)
{
    // If its a Miner or Core, ALWAYS show building symbol
    // Regardless if theres an item inside; the building is too big to hide
    if (tile.kind == MINER)
        return "M";
    if (tile.kind == CORE)
        return "@";

    // If it's a belt or land, show the item if it exists
    if (tile.has_item)
    {
        return string(1, tile.item_symbol); // Char to string basically
    }

    // Show terrain (If tile is empty Land)
    if (tile.kind == LAND)
    {
        if (tile.terrain == OBSTACLE)
            return "#"; // Rock
        if (tile.terrain == RICH_VEIN)
            return "$"; // Gold
        return "."; // Dirt
    }

    // If no item, show the empty belt arrow or tile dot
    switch (tile.kind)
    {
    case BELT:
        if (tile.dir == NORTH)
            return "^";
        if (tile.dir == SOUTH)
            return "v";
        if (tile.dir == WEST)
            return "<";
        return ">";
    default:
        return ".";
    }
}

void save_game(const game_data &game, string filename)
{
    ofstream file(filename);

    // Write the stats
    file << game.money << "," << game.score << "," << game.core_temperature << ",";
    file << game.map.width << "," << game.map.height << "," << game.game_time_seconds << "\n";
    // Write the grid
    for (int y = 0; y < game.map.height; y++)
    {
        for (int x = 0; x < game.map.width; x++)
        {
            tile_data t = game.map.tiles[y][x];

            // Casting Enums to int so they save as numbers instead of words
            file << x << ","
                << y << ","
                << (int)t.kind << ","
                << (int)t.dir << ","
                << (int)t.terrain << "\n";
        }
    }

    // File closes automatically here when the function ends
    write_line("Game Saved to" + filename);
}

game_data load_game(string filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        write_line("No save file found. Starting new game...");
        return new_game(12, 9);
    }

    string line;

    // Read stats
    if (!getline(file, line))
    {
        return new_game(12, 9);
    }

    // Helper function (sadly not built into C++), to split stats
    vector<string> stats = split_string(line, ',');

    int money = stoi(stats[0]);
    int score = stoi(stats[1]);
    double temp = stod(stats[2]);
    int w = stoi(stats[3]);
    int h = stoi(stats[4]);

    // Re-create the game world
    game_data game = new_game(w, h);
    game.money = money;
    game.score = score;
    game.core_temperature = temp;

    // Read grid from remaining lines
    while (getline(file, line))
    {
        vector<string> data = split_string(line, ',');
        int x = stoi(data[0]);
        int y = stoi(data[1]);

        // Input validation to not crash if file is corrupted
        if (x >= 0 && x < w && y >= 0 && y < h)
        {
            tile_data &t = game.map.tiles[y][x];

            // Convert numbers back to enums
            t.kind = (tile_kind)stoi(data[2]);
            t.dir = (direction)stoi(data[3]);
            t.terrain = (terrain_kind)stoi(data[4]);
        }
    }

    write_line("Game Loaded Successfully!");
    return game;
}

void check_and_save_highscore(game_data &game)
{
    // Read old high score from file
    int best_score = 0;
    ifstream infile("highscore.csv");
    if (infile.is_open())
    {
        string line;
        if (getline(infile, line))
        {
            // Format: Score, Time
            vector<string> parts = split_string(line, ',');
            if (parts.size() >= 1)
                best_score = stoi(parts[0]);
        }
        infile.close();
    }

    // Update high score if beaten
    if (game.score > best_score)
        best_score = game.score;
    game.high_score = best_score;

    // Save back to file
    // Overwrite the file every time to keep it simple
    ofstream outfile("highscore.csv");
    outfile << best_score << "," << game.game_time_seconds << "\n";
    outfile.close();
}
// This file will handle the visual for the cli version
#include "aether.h"
#include "splashkit.h"
#include "utilities.h"

void draw_buffer_status(const game_data &game)
{
    write("PROCESSOR QUEUE: [CORE] <== ");

    if (game.core_buffer->first == nullptr)
    {
        write_line("(Idle)");
    }
    else
    {
        node<char> *current = game.core_buffer->first;
        int count = 0;

        // Display the first 5 ores only (to keep it clean)
        while (current != nullptr && count < 5)
        {
            write("(" + string(1, current->data) + ") ");
            current = current->next;
            count++;
        }

        if (current != nullptr)
            write("... (+ more)");
        write_line("");
    }
}

void draw_game(const game_data &game)
{
    write_line("\n\n\n\n\n");
    write_line("=== PROJECT AETHER ===");
    write_line("MONEY: $" + to_string(game.money));
    write_line("SCORE: " + to_string(game.score));

    draw_buffer_status(game);

    write_line("-----------------------");
    write("   ");
    for (int i = 0; i < game.map.width; i++)
        write(to_string(i) + " ");
    write_line("");

    for (int y = 0; y < game.map.height; y++)
    {
        write(to_string(y) + "| ");
        for (int x = 0; x < game.map.width; x++)
        {
            write(tile_to_string(game.map.tiles[y][x]) + " ");
        }
        write_line("");
    }
    write_line("-----------------------");
}
void run_terminal_mode()
{
    game_data game = new_game(8, 8);
    string input;

    do
    {
        draw_game(game);

        bool valid_action = false;

        // Input Loop: Keeps asking until valid, prevents screen from clearing
        while (!valid_action)
        {
            write_line("COMMANDS: [n]ext tick | [b]uild | [q]uit");
            write("Action: ");

            input = read_line();

            if (input == "n" || input == "")
            {
                update_simulation(game);
                valid_action = true;
            }
            else if (input == "b")
            {
                write_line("BUILD MENU:");
                write_line("1. Miner ($50)");
                write_line("2. Belt  ($10)");
                write_line("3. Core  ($0)");

                int type = read_integer("Select Structure (1-3): ");
                int x = read_integer("X Coordinate: ");
                int y = read_integer("Y Coordinate: ");

                // Ask for direction
                write_line("Direction: 0:North, 1:East, 2:South, 3:West");
                int dir_int = read_integer("Dir: ");

                direction dir = EAST; // Default
                if (dir_int == 0)
                    dir = NORTH;
                if (dir_int == 1)
                    dir = EAST;
                if (dir_int == 2)
                    dir = SOUTH;
                if (dir_int == 3)
                    dir = WEST;

                tile_kind kind = LAND;
                if (type == 1)
                    kind = MINER;
                if (type == 2)
                    kind = BELT;
                if (type == 3)
                    kind = CORE;

                place_structure(game, x, y, kind, dir);
                write_line("Construction Complete.");
                valid_action = true;
            }
            else if (input == "q")
            {
                valid_action = true; // Allow loop to exit
            }
            else
            {
                write_line("Invalid command. Try again.");
                // Loop repeats, but does NOT call draw_game()
            }
        }
    } while (input != "q");
}
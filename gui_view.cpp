#include "splashkit.h"
#include "aether.h"
#include "utilities.h"
#include "audio.h"
#include <string>

using std::to_string;

// CONSTANTS
const int TILE_SIZE = 64;
const int UI_HEIGHT = 120;
const int TOOLBARY_Y = 520; // This where the UI starts

// ---------Visualizing the UI helpers--------------
/**
 * Draw the Linked List buffer queue
 * 
 * @param game 
 * @param x_start 
 * @param y_start 
 */
void draw_buffer_queue(const game_data &game, int x_start, int y_start)
{
    draw_text("CORE BUFFER:", COLOR_WHITE, "Arial", 14, x_start, y_start);

    // Draw the "Pipe" background
    fill_rectangle(COLOR_BLACK, x_start, y_start + 20, 200, 30);
    draw_rectangle(COLOR_GRAY, x_start, y_start + 20, 200, 30);

    // If empty, show empty text
    if (game.core_buffer->first == nullptr)
    {
        draw_text("(EMPTY)", COLOR_DARK_GRAY, "Arial", 12, x_start + 10, y_start + 28);
    }
    else
    {
        // Traverse linked list and draw items
        node<char> *current = game.core_buffer->first;
        int offset = 0;

        // Draw up to 6 items so it doesn't overflow
        while (current != nullptr && offset < 6)
        {
            int dx = x_start + 10 + (offset * 30);
            int dy = y_start + 25;

            // Draw the ores
            fill_circle(COLOR_CYAN, dx + 10, dy + 10, 8);
            draw_circle(COLOR_WHITE, dx + 10, dy + 10, 8);

            current = current->next;
            offset++;
        }

        // If there are more items, indicate with +...
        if (current != nullptr)
            draw_text("+...", COLOR_WHITE, "Arial", 10, x_start + 180, y_start + 28);
    }
}

/**
 * Draw the core overheat warning bar and text
 * 
 * @param game 
 * @param map_x_pixels 
 * @param map_y_pixels 
 */
void draw_overheat_warning(const game_data &game, int map_x_pixels, int map_y_pixels)
{
    // Draw Bar Background
    fill_rectangle(COLOR_BLACK, map_x_pixels, map_y_pixels + 80, 200, 20);

    // Calculate color (Green -> Yellow -> Red)
    color bar_color = COLOR_GREEN;
    if (game.core_temperature > 50)
        bar_color = COLOR_ORANGE;
    if (game.core_temperature > 80)
        bar_color = COLOR_RED;

    // Draw Heat Level
    float width = (game.core_temperature / 100.0f) * 200.0f; // 200 max width
    fill_rectangle(bar_color, map_x_pixels, map_y_pixels + 80, width, 20);
    draw_rectangle(COLOR_WHITE, map_x_pixels, map_y_pixels + 80, 200, 20); // Border

    draw_text("CORE TEMP", COLOR_WHITE, "Arial", 10, map_x_pixels, map_y_pixels + 68);

    // The Warning Text
    // Only show if the timer is active
    if (game.overhead_warning_timer > 0)
    {
        // Show for 2 out of every 3 ticks
        if (game.overhead_warning_timer % 3 > 1) // Timer trick to flicker
        {
            int cx = screen_width() / 2;
            int cy = screen_height() / 2;

            // Draw a red box behind the text
            fill_rectangle(COLOR_RED, cx - 150, cy - 30, 300, 60);
            draw_rectangle(COLOR_WHITE, cx - 150, cy - 30, 300, 60);

            draw_text("SYSTEM FAILURE!", COLOR_WHITE, "Arial", 24, cx - 90, cy - 10);
            draw_text("-$200 FINE APPLIED", COLOR_YELLOW, "Arial", 14, cx - 60, cy + 15);
        }
    }
}

/**
 * Draw the direction selection widget
 * 
 * @param dir 
 * @param x 
 * @param y 
 */
void draw_direction_widget(direction dir, int x, int y)
{
    draw_text("ROTATION (R)", COLOR_WHITE, "Arial", 14, x, y);

    // Draw compass circle
    fill_circle(COLOR_DARK_SLATE_GRAY, x + 40, y + 50, 30);
    draw_circle(COLOR_LIGHT_GRAY, x + 40, y + 50, 30);

    // Draw arrow based on direction
    int cx = x + 40;
    int cy = y + 50;
    int len = 20;

    if (dir == NORTH)
        draw_line(COLOR_YELLOW, cx, cy + 10, cx, cy - len);
    if (dir == SOUTH)
        draw_line(COLOR_YELLOW, cx, cy - 10, cx, cy + len);
    if (dir == EAST)
        draw_line(COLOR_YELLOW, cx - 10, cy, cx + len, cy);
    if (dir == WEST)
        draw_line(COLOR_YELLOW, cx + 10, cy, cx - len, cy);

    // Draw arrow heads
    if (dir == NORTH)
        fill_circle(COLOR_YELLOW, cx, cy - len, 5);
    if (dir == SOUTH)
        fill_circle(COLOR_YELLOW, cx, cy + len, 5);
    if (dir == EAST)
        fill_circle(COLOR_YELLOW, cx + len, cy, 5);
    if (dir == WEST)
        fill_circle(COLOR_YELLOW, cx - len, cy, 5);
}

/**
 * Draw a tool button for the toolbar
 * 
 * @param kind 
 * @param x 
 * @param y 
 * @param is_selected 
 */
void draw_tool_button(tile_kind kind, int x, int y, bool is_selected)
{
    // Highlight logic
    color bg = is_selected ? COLOR_YELLOW : COLOR_DARK_GRAY;
    color fg = is_selected ? COLOR_BLACK : COLOR_WHITE;

    fill_rectangle(bg, x, y, 90, 50);
    draw_rectangle(COLOR_WHITE, x, y, 90, 50);

    string label = "???";
    string cost = "$0";

    if (kind == MINER)
    {
        label = "(1) MINER";
        cost = "$50";
    }
    if (kind == BELT)
    {
        label = "(2) BELT";
        cost = "$10";
    }
    if (kind == CORE)
    {
        label = "(3) CORE";
        cost = "$0";
    }
    if (kind == LAND)
    {
        label = "(4) DELETE";
        cost = "";
    }

    draw_text(label, fg, "Arial", 12, x + 5, y + 10);
    draw_text(cost, fg, "Arial", 10, x + 5, y + 30);
}

// Helper function: Draws a single tile based on its data
void draw_tile_visuals(const tile_data &tile, int x_pos, int y_pos)
{
    // Draw base terrain
    if (tile.terrain == OBSTACLE)
    {
        // Dark Rock Color
        fill_rectangle(COLOR_DARK_SLATE_GRAY, x_pos, y_pos, TILE_SIZE, TILE_SIZE);
        // Draw some rocky detail
        fill_circle(COLOR_DIM_GRAY, x_pos + 15, y_pos + 15, 10);
        fill_circle(COLOR_DIM_GRAY, x_pos + 40, y_pos + 40, 15);
    }
    else if (tile.terrain == RICH_VEIN)
    {
        // Earthy Ground
        fill_rectangle(COLOR_YELLOW_GREEN, x_pos, y_pos, TILE_SIZE, TILE_SIZE);
        // Gold Specs
        fill_circle(COLOR_GOLD, x_pos + 20, y_pos + 20, 5);
        fill_circle(COLOR_GOLD, x_pos + 50, y_pos + 15, 4);
        fill_circle(COLOR_GOLD, x_pos + 30, y_pos + 50, 6);
    }
    else // Normal Terrain
    {
        // Standard Grass
        fill_rectangle(COLOR_LAWN_GREEN, x_pos, y_pos, TILE_SIZE, TILE_SIZE);
    }

    // Draw Grid Lines (Always)
    draw_rectangle(COLOR_LIGHT_GRAY, x_pos, y_pos, TILE_SIZE, TILE_SIZE);

    // Draw Structures
    if (tile.kind == MINER)
    {
        // Grey Box with drill center 
        // +5 Padding to push to center, -10 Padding to prevent spilling out
        // Formula Draw(x + PADDING, y + PADDING, WIDTH - (PADDING * 2), HEIGHT - (PADDING * 2))
        fill_rectangle(COLOR_DIM_GRAY, x_pos + 5, y_pos + 5, TILE_SIZE - 10, TILE_SIZE - 10);
        fill_rectangle(COLOR_LIGHT_GRAY, x_pos + 20, y_pos + 20, TILE_SIZE - 40, TILE_SIZE - 40);
    }
    else if (tile.kind == CORE)
    {
        // Glowing Core
        fill_circle(COLOR_DARK_SLATE_BLUE, x_pos + TILE_SIZE / 2, y_pos + TILE_SIZE / 2, TILE_SIZE / 2 - 5);
        fill_circle(COLOR_MEDIUM_PURPLE, x_pos + TILE_SIZE / 2, y_pos + TILE_SIZE / 2, TILE_SIZE / 4);
    }
    else if (tile.kind == BELT)
    {
        // Conveyor Path
        fill_rectangle(COLOR_DARK_GRAY, x_pos + 10, y_pos + 10, TILE_SIZE - 20, TILE_SIZE - 20);

        // Direction Arrow Calculation
        int cx = x_pos + TILE_SIZE / 2;
        int cy = y_pos + TILE_SIZE / 2;
        int offset = 15;

        // Draw a simple white line indicating flow
        if (tile.dir == NORTH)
            draw_line(COLOR_WHITE, cx, cy + offset, cx, cy - offset);
        if (tile.dir == SOUTH)
            draw_line(COLOR_WHITE, cx, cy - offset, cx, cy + offset);
        if (tile.dir == EAST)
            draw_line(COLOR_WHITE, cx - offset, cy, cx + offset, cy);
        if (tile.dir == WEST)
            draw_line(COLOR_WHITE, cx + offset, cy, cx - offset, cy);
    }

    // Draw Items (The "Juice")
    if (tile.has_item)
    {
        // A bright cyan ore floating on top
        fill_circle(COLOR_CYAN, x_pos + TILE_SIZE / 2, y_pos + TILE_SIZE / 2, 8);
        draw_circle(COLOR_WHITE, x_pos + TILE_SIZE / 2, y_pos + TILE_SIZE / 2, 8);
    }
}

/**
 * Draw the entire GUI view
 * 
 * @param game 
 * @param selected_tool 
 * @param selected_dir 
 */ 
void draw_gui(const game_data &game, tile_kind selected_tool, direction selected_dir)
{
    clear_screen(COLOR_WHITE);

    // Draw map
    for (int y = 0; y < game.map.height; y++)
    {
        for (int x = 0; x < game.map.width; x++)
        {
            // Use helper function
            draw_tile_visuals(game.map.tiles[y][x], x * TILE_SIZE, y * TILE_SIZE);
        }
    }

    // Draw mouse hover
    int hover_x = pixel_to_grid(mouse_x(), TILE_SIZE) * TILE_SIZE;
    int hover_y = pixel_to_grid(mouse_y(), TILE_SIZE) * TILE_SIZE;

    // Draw within map bounds only
    if (hover_y < game.map.height * TILE_SIZE)
    {
        // Draw a transparent white box
        fill_rectangle(rgba_color(255, 255, 255, 100), hover_x, hover_y, TILE_SIZE, TILE_SIZE);
        draw_rectangle(COLOR_YELLOW, hover_x, hover_y, TILE_SIZE, TILE_SIZE);
    }

    // Draw UI background
    int map_bottom = game.map.height * TILE_SIZE;
    fill_rectangle(COLOR_DARK_SLATE_BLUE, 0, map_bottom, screen_width(), UI_HEIGHT);

    // Draw stats (Left Side)
    draw_text("MONEY: $" + to_string(game.money), COLOR_GREEN, "Arial", 16, 20, map_bottom + 10);
    draw_text("SCORE: " + to_string(game.score), COLOR_CYAN, "Arial", 16, 20, map_bottom + 30);
    draw_text("BEST:  " + to_string(game.high_score), COLOR_GOLD, "Arial", 16, 20, map_bottom + 50);
    // Timer
    draw_text("TIME: " + format_time(game.game_time_seconds), COLOR_WHITE, "Arial", 16, 20, map_bottom + 70);

    // Instructions (Middle)
    int instr_x = 150;
    draw_text("[S] SAVE", COLOR_WHITE, "Arial", 12, instr_x, map_bottom + 10);
    draw_text("[L] LOAD", COLOR_WHITE, "Arial", 12, instr_x, map_bottom + 30);
    draw_text("[N] RESET", COLOR_WHITE, "Arial", 12, instr_x, map_bottom + 50);
    draw_text("[R] ROTATE", COLOR_WHITE, "Arial", 12, instr_x, map_bottom + 70);

    // Widgets (Middle Right)
    draw_buffer_queue(game, 240, map_bottom + 10);
    draw_direction_widget(selected_dir, 460, map_bottom + 10);
    draw_overheat_warning(game, 240, map_bottom + 10);


    // Tools (Right Side)
    int btn_x = 550;
    int btn_y = map_bottom + 20;
    draw_tool_button(MINER, btn_x, btn_y, selected_tool == MINER);
    draw_tool_button(BELT, btn_x + 90, btn_y, selected_tool == BELT);
    draw_tool_button(CORE, btn_x, btn_y + 60, selected_tool == CORE);
    draw_tool_button(LAND, btn_x + 90, btn_y + 60, selected_tool == LAND);
}

/**
 * Main GUI Mode Loop
 * 
 */
void run_gui_mode()
{
    int map_w = 12;
    int map_h = 9;
    open_window("Project Aether", map_w * TILE_SIZE, (map_h * TILE_SIZE) + UI_HEIGHT); 

    game_data game = new_game(map_w, map_h);
    game_audio audio = load_game_audio();
    start_music(audio);

    tile_kind current_tool = MINER;
    direction current_dir = EAST;
    long frames = 0;

    while (!quit_requested())
    {
        process_events();

        // TOOL SELECTION (Keyboard)
        if (key_typed(NUM_1_KEY))
            current_tool = MINER;
        if (key_typed(NUM_2_KEY))
            current_tool = BELT;
        if (key_typed(NUM_3_KEY))
            current_tool = CORE;
        if (key_typed(NUM_4_KEY))
            current_tool = LAND;

        // ROTATION
        if (key_typed(R_KEY) || mouse_clicked(RIGHT_BUTTON))
        {
            int d = (int)current_dir;
            d = (d + 1) % 4;
            current_dir = (direction)d;
            play_sfx(audio, "rot"); // Direct sound
        }

        // BUILDING
        if (mouse_clicked(LEFT_BUTTON))
        {
            int grid_x = pixel_to_grid(mouse_x(), TILE_SIZE);
            int grid_y = pixel_to_grid(mouse_y(), TILE_SIZE);

            // Validation and (Logic to detect change for audio)
            if (grid_y < game.map.height && grid_y >= 0)
            {
                tile_kind old_k = game.map.tiles[grid_y][grid_x].kind;
                place_structure(game, grid_x, grid_y, current_tool, current_dir);
                tile_kind new_k = game.map.tiles[grid_y][grid_x].kind;

                // Only play sound if something actually changed
                if (old_k != new_k)
                {
                    if (current_tool == LAND)
                        play_sfx(audio, "delete");
                    else if (current_tool == MINER)
                        play_sfx(audio, "miner");
                    else if (current_tool == BELT)
                        play_sfx(audio, "belt");
                    else if (current_tool == CORE)
                        play_sfx(audio, "core");
                }
            }
        }

        // SIMULATION
        if (frames % 60 == 0)
        {
            // Run Sim and Get Report
            simulation_report report = update_simulation(game);

            // Play 1 sound per tick regardless of how many items moved
            if (report.items_moved)
            {
                play_sfx(audio, "move");
            }
            if (report.core_consumed)
                play_sfx(audio, "eat");
            if (report.explosion_occurred)
            {
                stop_sound_effect("alarm");
                play_sfx(audio, "boom");
            }
            // Continuous States (Warning)
            if (game.core_temperature > 80 && !game.core_overheated)
            {
                play_sfx(audio, "alarm");
            }
        }

        // SAVE/LOAD SYSTEM
        if (key_typed(S_KEY))
        {
            save_game(game, "savegame.csv");
            play_sfx(audio, "save");
        }

        if (key_typed(L_KEY))
        {
            // Need to reload the whole game object
            stop_sound_effect("alarm");
            game = load_game("savegame.csv");
            play_sfx(audio, "reset");
        }
        if (key_typed(N_KEY))
        {
            stop_sound_effect("alarm");
            game = new_game(map_w, map_h);
            play_sfx(audio, "reset");
        }

        draw_gui(game, current_tool, current_dir);

        refresh_screen(60);
        frames++;
    }

    close_window("Project Aether");
}
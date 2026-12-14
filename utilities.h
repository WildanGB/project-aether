#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <string>

using std::vector;
using std::string;

/**
 * Read a string from the user
 *
 * @param prompt the message to show the user
 * @returns the string entered
 */
string read_string(string prompt);

/**
 * Read an integer from the user
 *
 * @param prompt the message to show the user
 * @returns the integer entered
 */
int read_integer(string prompt);

/**
 * Read an integer from the user within a specified range
 *
 * @param prompt the message to show the user
 * @param low the minimum acceptable value
 * @param high the maximum acceptable value
 * @returns the integer entered
 */
int read_integer(string prompt, int low, int high);

/**
 * Read a double from the user
 *
 * @param prompt the message to show the user
 * @returns the double entered
 */
double read_double(string prompt);

/**
 * Translates pixel coordinates to tile coordinate
 * 
 * @param pixel_pos the pixel positioning
 * @param tile_size the size of the tile
 * @return the int tile coordinate
 */
int pixel_to_grid(int pixel_pos, int tile_size);

/**
 * Splits a string into parts based on a delimiter
 *
 * @param s the string to split
 * @param delimiter the character to split on
 * @return vector<string> of parts
 */
vector<string> split_string(const string &s, char delimiter);

/**
 * Formats time in seconds to MM:SS format
 *
 * @param seconds the time in seconds
 * @return formatted time string
 */
string format_time(long seconds);


#endif
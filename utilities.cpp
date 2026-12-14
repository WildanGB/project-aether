#include "utilities.h"
#include "splashkit.h"
using std::to_string;

string read_string(string prompt)
{
    write(prompt);
    return read_line();
}

int read_integer(string prompt){
    string line = read_string(prompt);
    while (!is_integer(line))
    {
        write_line("Please enter a whole number.");
        line = read_string(prompt);
    }
    return stoi(line);
}

int read_integer(string prompt, int low, int high)
{
    string line = read_string(prompt);
    while (!is_integer(line))
    {
        write_line("Please enter a whole number.");
        line = read_string(prompt);
    }

    int value = stoi(line);
    while (value < low || value > high)
    {
        write_line("Please enter a whole number between " + to_string(low) + " and " + to_string(high) + ".");
        line = read_string(prompt);
        while (!is_integer(line))
        {
            write_line("Please enter a whole number.");
            line = read_string(prompt);
        }
        value = stoi(line);
    }
    return value;
}

double read_double(string prompt)
{
    string line = read_string(prompt);
    while (!is_double(line))
    {
        write_line("Please enter a number.");
        line = read_string(prompt);
    }
    return stod(line);
}

int pixel_to_grid(int pixel_pos, int tile_size)
{
    if (pixel_pos < 0) return -1;
    return pixel_pos / tile_size; // Integer division will handle the floor by itself
}

vector<string> split_string(const string &s, char delimiter)
{
    vector<string> result;
    
    string current_word = "";
    
    // Loop through every character in the string
    for (int i = 0; i < s.length(); i++)
    {
        char c = s[i];
        
        // If we hit the delimiter (comma), save the word and reset
        if (c == delimiter)
        {
            result.push_back(current_word);
            current_word = "";
        }
        else
        {
            // Otherwise, keep building the word
            current_word += c;
        }
    }
    
    // Last word after the final comma
    result.push_back(current_word);
    
    return result;
}

// Helper to format 125 seconds to "02:05"
string format_time(long seconds)
{
    long mins = seconds / 60;
    long secs = seconds % 60;
    
    string m_str = to_string(mins);
    string s_str = to_string(secs);
    
    if (mins < 10) m_str = "0" + m_str;
    if (secs < 10) s_str = "0" + s_str;
    
    return m_str + ":" + s_str;
}
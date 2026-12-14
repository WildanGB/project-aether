// This file acts as a Selector file basically
#include "splashkit.h"
#include "utilities.h"


// Declare functions from terminal_view and gui_view
void run_terminal_mode(); 
void run_gui_mode();

int main()
{
    write_line("Select Mode:");
    write_line("1. Terminal (Prototype/Tutorial)");
    write_line("2. Graphical Interface (Full Game)");
    
    int choice = read_integer("Choice: ");
    
    if (choice == 1) run_terminal_mode();
    else run_gui_mode();    
}
#include <allegro5/allegro.h>  // Include the Allegro library for graphics, input, etc.
#include "Game.hpp"            // Include the header file for the Game class

int main() {
    Game game;                 // Create an instance of the Game class
    if (!game.init()) return -1;  // Initialize the game; if initialization fails, exit with error code -1
    game.run();                // Start the main game loop
    game.shutdown();          // Clean up and shut down the game
    return 0;                 // Exit the program successfully
}
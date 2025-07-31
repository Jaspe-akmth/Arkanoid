#ifndef GAME_HPP
#define GAME_HPP

// Allegro includes for core systems, fonts, primitives, and TrueType font support
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

#include <vector>
#include <iostream>
#include <cmath>
#include <fstream>
#include <algorithm>

#include "Paddle.hpp"
#include "Ball.hpp"
#include "Brick.hpp"
#include "Level.hpp"
#include "Bonus.hpp"
#include "Laser.hpp"
#include "utils.hpp"

constexpr int MAX_LEVEL = 10;  // Maximum number of levels in the game

// Global variables shared across translation units
extern std::vector<Bonus> bonuses;  // Active bonuses in the game
extern bool laserActive;            // Whether the laser power-up is active
extern std::vector<Laser> lasers;   // List of active lasers

class Game {
public:
    Game();              // Constructor
    bool init();         // Initialize Allegro and game objects
    void run();          // Start the main game loop
    void shutdown();     // Clean up and shut down the game
    void releaseBall();  // Release the ball from the paddle
    float currentBallSpeed = BALL_SPEED;        // Current speed of the ball
    double lastSpeedAdjustTime = 0;             // Last time speed was adjusted
    void spawnBalls(float x, float y);          // Spawn additional balls
    void updateBallSpeed();                     // Adjust ball speed based on gameplay

private:
    void update();          // Update game state (movement, logic)
    void render();          // Draw everything on screen
    void handleEvents();    // Handle user input and events
    void checkCollisions(); // Detect and handle collisions
    void resetLevel();      // Reset or load a new level
    void gameOver(bool won); // Handle game over screen or logic

    int bestScore = 0;      // Highest score saved
    void loadBestScore();   // Load the best score from file
    void saveBestScore();   // Save the best score to file
    int pointsForColor(BrickColor color); // Return point value based on brick color

    // Allegro objects
    ALLEGRO_DISPLAY* display;          // Game window
    ALLEGRO_EVENT_QUEUE* eventQueue;   // Event queue for inputs and timers
    ALLEGRO_TIMER* timer;              // Game timer
    ALLEGRO_FONT* font;                // Font for general UI
    ALLEGRO_FONT* bonusFont = nullptr; // Font for displaying bonus letters

    // Game state
    bool running;        // Whether the game is running
    bool redraw;         // Whether the screen needs to be redrawn
    int score;           // Player's current score
    int lives;           // Remaining lives

    // Laser-related timing
    double lastLaserTime = 0;          // Last time a laser was fired
    const double laserCooldown = 0.3;  // Time between laser shots

    // Input states
    bool leftPressed = false;          // Whether left movement is pressed
    bool rightPressed = false;         // Whether right movement is pressed
    int levelNumber = 1;               // Current level number

    Paddle paddle;                     // The player's paddle
    std::vector<Ball> balls;           // List of balls in play
    Level level;                       // The current level (bricks)

    // Sticky paddle bonus
    bool stickyActive = false;         // Whether sticky paddle is active
    bool ballStuck = false;            // Whether the ball is currently stuck to the paddle
    double stuckStartTime = 0;         // When the ball became stuck
};

#endif
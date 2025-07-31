#ifndef UTILS_HPP
#define UTILS_HPP

// Screen dimensions
const int SCREEN_WIDTH = 800;   // Width of the game window
const int SCREEN_HEIGHT = 600;  // Height of the game window

// Paddle properties
const int PADDLE_WIDTH = 100;        // Width of the paddle
const int PADDLE_HEIGHT = 20;        // Height of the paddle
const float PADDLE_SPEED = 5.0f;     // Speed at which the paddle moves

// Ball properties
const int BALL_SIZE = 10;            // Size (diameter) of the ball
const float BALL_SPEED = 2.5f;       // Speed at which the ball moves

// Brick grid configuration
const int BRICK_ROWS = 8;            // Number of brick rows
const int BRICK_COLS = 14;           // Number of brick columns

// Brick size (calculated based on screen width and number of columns)
const int BRICK_WIDTH = SCREEN_WIDTH / BRICK_COLS;  // Width of each brick
const int BRICK_HEIGHT = 20;                        // Height of each brick

#endif
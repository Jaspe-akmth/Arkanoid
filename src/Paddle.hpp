#ifndef PADDLE_HPP
#define PADDLE_HPP

#include <allegro5/allegro_primitives.h>  // Include Allegro for drawing primitives (like rectangles)
#include "utils.hpp"                      // Include game constants
#include <algorithm>                      // Include algorithm for std::min, std::max, etc.

class Paddle {
public:
    Paddle();                  // Constructor

    void moveTo(float mouseX); // Move paddle to a specific x-position (usually based on mouse)
    void moveLeft();           // Move paddle to the left
    void moveRight();          // Move paddle to the right
    void update();             // Update paddle position/state if needed
    void draw() const;         // Draw the paddle on screen

    // Getters for paddle position and dimensions
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;

    // Setters for modifying paddle width
    void setWidth(float w);    // Set paddle width to a specific value
    void resetWidth();         // Reset paddle width to default

    // Constants for default and max paddle width
    constexpr static float DEFAULT_PADDLE_WIDTH = 80.0f;
    constexpr static float MAX_PADDLE_WIDTH = 250.0f;

private:
    float x, y;                // Paddle's position (top-left corner)
    float width;               // Current width of the paddle
};

#endif
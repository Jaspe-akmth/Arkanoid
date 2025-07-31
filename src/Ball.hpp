#ifndef BALL_HPP
#define BALL_HPP

#include "utils.hpp"                       // For constants like BALL_SIZE, SCREEN_WIDTH, etc.
#include <allegro5/allegro_primitives.h>   // For drawing the ball

class Ball {
public:
    Ball();              // Constructor

    void update();       // Update the ball's position based on its velocity
    void draw() const;   // Draw the ball on the screen
    void reset();        // Reset the ball to its initial position and velocity

    void bounceHorizontal();  // Invert horizontal direction (collision with vertical surface)
    void bounceVertical();    // Invert vertical direction (collision with horizontal surface)

    // Getters for position and velocity
    float getX() const;
    float getY() const;
    float getDX() const;
    float getDY() const;

    // Setters for position and velocity
    void setDX(float dx);
    void setDY(float dy);
    void setX(float xVal);
    void setY(float yVal);

private:
    float x, y;          // Position of the ball (center or top-left depending on usage)
    float dx, dy;        // Velocity components (direction and speed)
};

#endif
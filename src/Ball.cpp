#include "Ball.hpp"

// Constructor: initialize the ball by resetting its position and velocity
Ball::Ball() {
    reset();
}

// Reset the ball to the center of the screen with default velocity
void Ball::reset() {
    x = SCREEN_WIDTH / 2;
    y = SCREEN_HEIGHT / 2;
    dx = BALL_SPEED;     // Move to the right initially
    dy = -BALL_SPEED;    // Move upward initially
}

// Update the ball's position and handle wall collisions
void Ball::update() {
    x += dx;
    y += dy;

    // Bounce off left and right screen edges
    if (x < 0 || x + BALL_SIZE > SCREEN_WIDTH)
        bounceHorizontal();

    // Bounce off the top screen edge
    if (y < 0)
        bounceVertical();
}

// Draw the ball as a filled red circle
void Ball::draw() const {
    al_draw_filled_circle(x, y, BALL_SIZE / 2, al_map_rgb(255, 0, 0));
}

// Invert horizontal direction (used on left/right collision)
void Ball::bounceHorizontal() {
    dx = -dx;
}

// Invert vertical direction (used on top/paddle collision)
void Ball::bounceVertical() {
    dy = -dy;
}

// Getters for position and velocity
float Ball::getX() const { return x; }
float Ball::getY() const { return y; }
float Ball::getDX() const { return dx; }
float Ball::getDY() const { return dy; }

// Setters for velocity
void Ball::setDX(float d) { dx = d; }
void Ball::setDY(float d) { dy = d; }

// Setters for position
void Ball::setX(float xVal) {
    x = xVal;
}

void Ball::setY(float yVal) {
    y = yVal;
}
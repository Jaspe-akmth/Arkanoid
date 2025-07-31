#include "Paddle.hpp"

// Constructor: initialize paddle position and width
Paddle::Paddle()
        : x(SCREEN_WIDTH / 2 - DEFAULT_PADDLE_WIDTH / 2), // Centered horizontally
          y(SCREEN_HEIGHT - 30.0f),                      // Positioned near the bottom of the screen
          width(DEFAULT_PADDLE_WIDTH)                    // Default width
{}

// Move the paddle to follow the mouse's x-position
void Paddle::moveTo(float mouseX) {
    x = mouseX - width / 2;                         // Center the paddle around the mouse
    if (x < 0) x = 0;                               // Prevent going off the left edge
    if (x + width > SCREEN_WIDTH)                  // Prevent going off the right edge
        x = SCREEN_WIDTH - width;
}

// Move the paddle to the left using a constant speed
void Paddle::moveLeft() {
    x -= PADDLE_SPEED;
    if (x < 0) x = 0;                               // Prevent going off the left edge
}

// Move the paddle to the right using a constant speed
void Paddle::moveRight() {
    x += PADDLE_SPEED;
    if (x + width > SCREEN_WIDTH)                  // Prevent going off the right edge
        x = SCREEN_WIDTH - width;
}

// Update method (currently does nothing but can be extended)
void Paddle::update() {
}

// Set the paddle's width, clamped to a maximum value
void Paddle::setWidth(float w) {
    width = std::min(w, MAX_PADDLE_WIDTH);
}

// Reset the paddle's width to its default size
void Paddle::resetWidth() {
    width = DEFAULT_PADDLE_WIDTH;
}

// Draw the paddle as a filled white rectangle
void Paddle::draw() const {
    al_draw_filled_rectangle(x, y, x + width, y + PADDLE_HEIGHT, al_map_rgb(255, 255, 255));
}

// Getters for paddle properties
float Paddle::getX() const { return x; }
float Paddle::getY() const { return y; }
float Paddle::getWidth() const { return width; }
float Paddle::getHeight() const { return PADDLE_HEIGHT; }
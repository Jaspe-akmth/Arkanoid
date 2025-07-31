#include "Laser.hpp"

// Constructor: initialize laser position, speed, and set it as active
Laser::Laser(float x, float y)
        : x(x), y(y), speed(8.0f), active(true) {}

// Update the laser's position
void Laser::update() {
    y -= speed;                   // Move the laser upward
    if (y < 0) active = false;    // Deactivate the laser if it goes off-screen
}

// Draw the laser as a red vertical line
void Laser::draw() const {
    if (active)
        al_draw_line(x, y, x, y - 10, al_map_rgb(255, 0, 0), 2);  // Draw a red laser beam
}
#ifndef LASER_HPP
#define LASER_HPP

#include <allegro5/allegro_primitives.h>  // Include Allegro primitives for drawing

class Laser {
public:
    float x, y;      // Position of the laser (typically top-center of the paddle or power-up)
    float speed;     // Vertical speed of the laser (likely negative for upward movement)
    bool active;     // Whether the laser is currently active (on screen)

    Laser(float x, float y);  // Constructor to initialize position

    void update();            // Update the laser's position
    void draw() const;        // Draw the laser on the screen
};

#endif
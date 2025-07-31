#ifndef LASER_HPP
#define LASER_HPP

#include <allegro5/allegro_primitives.h>

class Laser {
public:
    float x, y;
    float speed;
    bool active;

    Laser(float x, float y);
    void update();
    void draw() const;
};

#endif
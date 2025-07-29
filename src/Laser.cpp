#include "Laser.hpp"
#include <allegro5/allegro_primitives.h>

Laser::Laser(float x, float y)
        : x(x), y(y), speed(8.0f), active(true) {}

void Laser::update() {
    y -= speed;
    if (y < 0) active = false;
}

void Laser::draw() const {
    if (active)
        al_draw_line(x, y, x, y - 10, al_map_rgb(255, 0, 0), 2);
}

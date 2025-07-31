#include "Bonus.hpp"

// Constructor: initialize position, bonus type, falling speed, and activation status
Bonus::Bonus(float x, float y, char type)
        : x(x), y(y), type(type), speed(2.5f), active(true) {}

// Update the bonus's vertical position (simulate falling)
void Bonus::update() {
    y += speed;
}

// Draw the bonus as a red circle with a letter inside
void Bonus::draw(ALLEGRO_FONT* font) const {
    if (!active) return;  // Do not draw if not active

    // Draw red circle
    al_draw_filled_circle(x, y, 10, al_map_rgb(255, 0, 0));

    // Draw the bonus type letter centered in the circle
    if (font) {
        al_draw_textf(font, al_map_rgb(255, 255, 255), x, y - 5, ALLEGRO_ALIGN_CENTER, "%c", type);
    }
}
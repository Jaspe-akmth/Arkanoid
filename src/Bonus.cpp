#include "Bonus.hpp"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

Bonus::Bonus(float x, float y, char type)
        : x(x), y(y), type(type), speed(2.5f), active(true) {}

void Bonus::update() {
    y += speed;
}

void Bonus::draw(ALLEGRO_FONT* font) const {
    if (!active) return;
    al_draw_filled_circle(x, y, 10, al_map_rgb(255, 0, 0));
    if (font) {
        al_draw_textf(font, al_map_rgb(255, 255, 255), x, y - 5, ALLEGRO_ALIGN_CENTER, "%c", type);
    }
}



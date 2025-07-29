#ifndef BONUS_HPP
#define BONUS_HPP

#include <allegro5/allegro_font.h>

class Bonus {
public:
    float x, y;
    void draw(ALLEGRO_FONT* font = nullptr) const;

    char type;   // mettre `type` avant `speed`
    float speed;
    bool active;

    Bonus(float x, float y, char type);
    void update();
    void draw() const;
};

#endif


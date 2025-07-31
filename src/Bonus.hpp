#ifndef BONUS_HPP
#define BONUS_HPP

#include <allegro5/allegro_font.h>         // For font rendering
#include <allegro5/allegro_primitives.h>   // For drawing shapes
#include <allegro5/allegro_ttf.h>          // For TrueType font support

class Bonus {
public:
    float x, y;            // Position of the bonus on screen

    // Draw the bonus (with optional font to display the letter)
    void draw(ALLEGRO_FONT* font = nullptr) const;

    char type;             // Type of bonus ('l' = laser, 'a' = enlarge paddle, etc.)
    float speed;           // Vertical speed of the falling bonus
    bool active;           // Whether the bonus is currently active (not caught or missed)

    // Constructor: initialize bonus with position and type
    Bonus(float x, float y, char type);

    // Update the position of the bonus (falling behavior)
    void update();

    // Draw method (could be redundant with the one above)
    void draw() const;
};

#endif
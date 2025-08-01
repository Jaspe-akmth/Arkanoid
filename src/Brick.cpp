#include "Brick.hpp"

// Constructor: initialize position, color, and default values
Brick::Brick(float xPos, float yPos, BrickColor c)
        : x(xPos), y(yPos), alive(true), color(c), bonus('\0') {}

// Draw the brick with the appropriate color and border
void Brick::draw(ALLEGRO_FONT* bonusFont) const {
    if (!alive) return;  // Do not draw if brick is destroyed

    ALLEGRO_COLOR fillColor;

    // Choose fill color based on brick color
    switch (color) {
        case BrickColor::SILVER:  fillColor = al_map_rgb(192, 192, 192); break;
        case BrickColor::GOLD:    fillColor = al_map_rgb(255, 215, 0);   break;
        case BrickColor::DEFAULT: fillColor = al_map_rgb(100, 200, 251); break;
        case BrickColor::WHITE:
            if (bonus == 'j') {
                fillColor = al_map_rgb(150, 150, 150); // Slightly darker if it contains bonus 'j'
            } else {
                fillColor = al_map_rgb(255, 255, 255);
            }
            break;
        case BrickColor::ORANGE:  fillColor = al_map_rgb(255, 165, 0);   break;
        case BrickColor::CYAN:    fillColor = al_map_rgb(0, 255, 255);   break;
        case BrickColor::GREEN:   fillColor = al_map_rgb(0, 255, 0);     break;
        case BrickColor::RED:     fillColor = al_map_rgb(255, 0, 0);     break;
        case BrickColor::BLUE:    fillColor = al_map_rgb(0, 0, 255);     break;
        case BrickColor::MAGENTA: fillColor = al_map_rgb(255, 0, 255);   break;
        case BrickColor::YELLOW:  fillColor = al_map_rgb(255, 255, 0);   break;
    }

    // Draw the brick's rectangle
    al_draw_filled_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, fillColor);

    // Draw bonus letter if present
    if (bonus != '\0' && bonusFont) {
        ALLEGRO_COLOR textColor = (color == BrickColor::WHITE) ? al_map_rgb(0, 0, 0) : al_map_rgb(255, 255, 255);
        al_draw_textf(bonusFont, textColor,
                      x + BRICK_WIDTH / 2, y + BRICK_HEIGHT / 2 - 6,
                      ALLEGRO_ALIGN_CENTER, "%c", toupper(bonus));
    }


    // Draw a border: red if silver brick is weak, black otherwise
    if (color == BrickColor::SILVER && hitCount == 1)
        al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(255, 0, 0), 2);
    else
        al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(0, 0, 0), 1);
}

// Return whether the brick is still active
bool Brick::isAlive() const { return alive; }

// Mark the brick as destroyed
void Brick::destroy() { alive = false; }

// Getters for position and size
float Brick::getX() const { return x; }
float Brick::getY() const { return y; }
float Brick::getWidth() const { return BRICK_WIDTH; }
float Brick::getHeight() const { return BRICK_HEIGHT; }

// Getters/setters for color and bonus
BrickColor Brick::getColor() const { return color; }
char Brick::getBonus() const { return bonus; }
void Brick::setBonus(char b) {
    bonus = b;
    if (b == 'a') color = BrickColor::BLUE;     // capsule bleue pour agrandissement
    else if (b == 'c') color = BrickColor::GREEN; // capsule verte pour collant
}

// Handle hit logic: decrease hit count and destroy if needed
void Brick::hit() {
    if (color == BrickColor::GOLD) return;  // Gold bricks are indestructible
    if (--hitCount <= 0) destroy();
}

// Check if the brick is indestructible
bool Brick::isIndestructible() const {
    return color == BrickColor::GOLD;
}

// Get/set the number of hits the brick can take
int Brick::getHitCount() const {
    return hitCount;
}
void Brick::setHitCount(int count) {
    hitCount = count;
}
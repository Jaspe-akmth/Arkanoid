#include "Brick.hpp"
#include "utils.hpp"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <cctype>  // pour toupper()


Brick::Brick(float xPos, float yPos, BrickColor c)
        : x(xPos), y(yPos), alive(true), color(c), bonus('\0') {}

void Brick::draw(ALLEGRO_FONT* bonusFont) const {
    if (!alive) return;

    ALLEGRO_COLOR col;
    switch (color) {
        case BrickColor::DEFAULT:   col = al_map_rgb(100, 200, 251); break; // bleu visuel pour niveau 1
        case BrickColor::WHITE:   col = al_map_rgb(255, 255, 255); break;
        case BrickColor::ORANGE:  col = al_map_rgb(255, 165, 0);   break;
        case BrickColor::CYAN:    col = al_map_rgb(0, 255, 255);   break;
        case BrickColor::GREEN:   col = al_map_rgb(0, 255, 0);     break;
        case BrickColor::RED:     col = al_map_rgb(255, 0, 0);     break;
        case BrickColor::BLUE:    col = al_map_rgb(0, 0, 255);     break;
        case BrickColor::MAGENTA: col = al_map_rgb(255, 0, 255);   break;
        case BrickColor::YELLOW:  col = al_map_rgb(255, 255, 0);   break;
    }

    al_draw_filled_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, col);
    al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(0, 0, 0), 1);

    if (bonus != '\0' && bonusFont) {
        al_draw_textf(bonusFont, al_map_rgb(255, 255, 255),
                      x + BRICK_WIDTH / 2, y + BRICK_HEIGHT / 2 - 6,  // vertical recentrage
                      ALLEGRO_ALIGN_CENTER, "%c", toupper(bonus));  // majuscule visible
    }
    al_draw_filled_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, col);

    ALLEGRO_COLOR fillColor;
    switch (color) {
        case BrickColor::SILVER:
            fillColor = al_map_rgb(192, 192, 192); // gris clair
            break;
        case BrickColor::GOLD:
            fillColor = al_map_rgb(255, 215, 0);   // doré
            break;
        default:
            fillColor = col; // les autres couleurs restent comme avant
            break;
    }

    al_draw_filled_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, fillColor);

// Contour rouge si brique SILVER touchée une fois
    if (color == BrickColor::SILVER && hitCount == 1)
        al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(255, 0, 0), 2);  // rouge
    else
        al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(0, 0, 0), 1);    // noir




}

bool Brick::isAlive() const { return alive; }
void Brick::destroy() { alive = false; }

float Brick::getX() const { return x; }
float Brick::getY() const { return y; }
float Brick::getWidth() const { return BRICK_WIDTH; }
float Brick::getHeight() const { return BRICK_HEIGHT; }

BrickColor Brick::getColor() const { return color; }
char Brick::getBonus() const { return bonus; }
void Brick::setBonus(char b) { bonus = b; }


void Brick::hit() {
    if (color == BrickColor::GOLD) return;  // jamais détruite
    if (--hitCount <= 0) destroy();
}

bool Brick::isIndestructible() const {
    return color == BrickColor::GOLD;
}

int Brick::getHitCount() const {
    return hitCount;
}

void Brick::setHitCount(int count) {
    hitCount = count;
}



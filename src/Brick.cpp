#include "Brick.hpp"
#include "utils.hpp"

Brick::Brick(float xPos, float yPos)
        : x(xPos), y(yPos), alive(true) {}

void Brick::draw() const {
    if (alive) {
        al_draw_filled_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(100, 200, 255));
        al_draw_rectangle(x, y, x + BRICK_WIDTH, y + BRICK_HEIGHT, al_map_rgb(0, 0, 0), 1);
    }
}

bool Brick::isAlive() const { return alive; }
void Brick::destroy() { alive = false; }

float Brick::getX() const { return x; }
float Brick::getY() const { return y; }
float Brick::getWidth() const { return BRICK_WIDTH; }
float Brick::getHeight() const { return BRICK_HEIGHT; }

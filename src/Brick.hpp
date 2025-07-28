#ifndef BRICK_HPP
#define BRICK_HPP

#include <allegro5/allegro_primitives.h>

// 🎨 Couleurs possibles des briques
enum class BrickColor {
    DEFAULT, WHITE, ORANGE, CYAN, GREEN, RED, BLUE, MAGENTA, YELLOW
};

class Brick {
public:
    Brick(float x, float y, BrickColor color = BrickColor::DEFAULT);
    void draw() const;
    bool isAlive() const;
    void destroy();
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    BrickColor getColor() const;

private:
    float x, y;
    bool alive;
    BrickColor color;
};

#endif


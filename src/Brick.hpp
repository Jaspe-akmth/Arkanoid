#ifndef BRICK_HPP
#define BRICK_HPP

#include <allegro5/allegro_primitives.h>

class Brick {
public:
    Brick(float x, float y);
    void draw() const;
    bool isAlive() const;
    void destroy();
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;

private:
    float x, y;
    bool alive;
};

#endif

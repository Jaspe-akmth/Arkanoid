#ifndef PADDLE_HPP
#define PADDLE_HPP

#include <allegro5/allegro_primitives.h>
#include "utils.hpp"
#include <algorithm>

class Paddle {
public:
    Paddle();
    void moveTo(float mouseX);
    void moveLeft();
    void moveRight();
    void update();
    void draw() const;
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    void setWidth(float w);
    void resetWidth();
    constexpr static float DEFAULT_PADDLE_WIDTH = 80.0f;
    constexpr static float MAX_PADDLE_WIDTH = 250.0f;

private:
    float x, y;
    float width;
};

#endif
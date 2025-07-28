#ifndef PADDLE_HPP
#define PADDLE_HPP

#include <allegro5/allegro_primitives.h>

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

private:
    float x, y;
};

#endif

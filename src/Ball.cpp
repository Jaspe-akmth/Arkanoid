#include "Ball.hpp"
#include "utils.hpp"
#include <allegro5/allegro_primitives.h>

Ball::Ball() {
    reset();
}

void Ball::reset() {
    x = SCREEN_WIDTH / 2;
    y = SCREEN_HEIGHT / 2;
    dx = BALL_SPEED;
    dy = -BALL_SPEED;
}

void Ball::update() {
    x += dx;
    y += dy;

    if (x < 0 || x + BALL_SIZE > SCREEN_WIDTH)
        bounceHorizontal();
    if (y < 0)
        bounceVertical();
}

void Ball::draw() const {
    al_draw_filled_circle(x, y, BALL_SIZE / 2, al_map_rgb(255, 0, 0));
}

void Ball::bounceHorizontal() {
    dx = -dx;
}

void Ball::bounceVertical() {
    dy = -dy;
}

float Ball::getX() const { return x; }
float Ball::getY() const { return y; }
float Ball::getDX() const { return dx; }
float Ball::getDY() const { return dy; }
void Ball::setDX(float d) { dx = d; }
void Ball::setDY(float d) { dy = d; }
void Ball::setX(float xVal) {
    x = xVal;
}

void Ball::setY(float yVal) {
    y = yVal;
}


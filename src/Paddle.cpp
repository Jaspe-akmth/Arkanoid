#include "Paddle.hpp"
#include "utils.hpp"
#include <algorithm>


Paddle::Paddle() : x(SCREEN_WIDTH / 2 - DEFAULT_PADDLE_WIDTH / 2), y(SCREEN_HEIGHT - 30.0f), width(DEFAULT_PADDLE_WIDTH) {}


void Paddle::moveTo(float mouseX) {
    x = mouseX - width / 2;
    if (x < 0) x = 0;
    if (x + width > SCREEN_WIDTH)
        x = SCREEN_WIDTH - width;

}


void Paddle::moveLeft() {
    x -= PADDLE_SPEED;
    if (x < 0) x = 0;

}

void Paddle::moveRight() {
    x += PADDLE_SPEED;
    if (x + width > SCREEN_WIDTH)
        x = SCREEN_WIDTH - width;

}

void Paddle::update() {
    // pour ajouter des effets plus tard
}

void Paddle::setWidth(float w) {
    width = std::min(w, MAX_PADDLE_WIDTH);  // limite
}

void Paddle::resetWidth() {
    width = DEFAULT_PADDLE_WIDTH;
}

void Paddle::draw() const {
    al_draw_filled_rectangle(x, y, x + width, y + PADDLE_HEIGHT, al_map_rgb(255, 255, 255));
}

float Paddle::getX() const { return x; }
float Paddle::getY() const { return y; }
float Paddle::getWidth() const { return width; }
float Paddle::getHeight() const { return PADDLE_HEIGHT; }

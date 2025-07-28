#include "Paddle.hpp"
#include "utils.hpp"

Paddle::Paddle() {
    x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2;
    y = SCREEN_HEIGHT - 40;
}

void Paddle::moveTo(float mouseX) {
    x = mouseX - PADDLE_WIDTH / 2;
    if (x < 0) x = 0;
    if (x + PADDLE_WIDTH > SCREEN_WIDTH)
        x = SCREEN_WIDTH - PADDLE_WIDTH;
}


void Paddle::moveLeft() {
    x -= PADDLE_SPEED;
    if (x < 0) x = 0;
}

void Paddle::moveRight() {
    x += PADDLE_SPEED;
    if (x + PADDLE_WIDTH > SCREEN_WIDTH)
        x = SCREEN_WIDTH - PADDLE_WIDTH;
}

void Paddle::update() {
    // pour ajouter des effets plus tard
}

void Paddle::draw() const {
    al_draw_filled_rectangle(x, y, x + PADDLE_WIDTH, y + PADDLE_HEIGHT, al_map_rgb(255, 255, 255));
}

float Paddle::getX() const { return x; }
float Paddle::getY() const { return y; }
float Paddle::getWidth() const { return PADDLE_WIDTH; }
float Paddle::getHeight() const { return PADDLE_HEIGHT; }

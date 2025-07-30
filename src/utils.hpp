#ifndef UTILS_HPP
#define UTILS_HPP

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

const int PADDLE_WIDTH = 100;
const int PADDLE_HEIGHT = 20;
const float PADDLE_SPEED = 5.0f;

const int BALL_SIZE = 10;
const float BALL_SPEED = 2.5f;

const int BRICK_ROWS = 8;
const int BRICK_COLS = 14;

// ⚠️ BRICK_WIDTH est maintenant dynamique pour que les briques remplissent toute la largeur
const int BRICK_WIDTH = SCREEN_WIDTH / BRICK_COLS;
const int BRICK_HEIGHT = 20;

#endif


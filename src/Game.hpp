#ifndef GAME_HPP
#define GAME_HPP

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <vector>
#include "Paddle.hpp"
#include "Ball.hpp"
#include "Brick.hpp"
#include "Level.hpp"

class Game {
public:
    Game();
    bool init();
    void run();
    void shutdown();

private:
    void update();
    void render();
    void handleEvents();
    void checkCollisions();
    void resetLevel();
    void gameOver(bool won);

    int bestScore = 0;
    void loadBestScore();
    void saveBestScore();
    int pointsForColor(BrickColor color);


    ALLEGRO_DISPLAY* display;
    ALLEGRO_EVENT_QUEUE* eventQueue;
    ALLEGRO_TIMER* timer;
    ALLEGRO_FONT* font;

    bool running;
    bool redraw;
    int score;
    int lives;

    bool leftPressed = false;
    bool rightPressed = false;
    int levelNumber = 1;



    Paddle paddle;
    Ball ball;
    Level level;
};

#endif

#ifndef GAME_HPP
#define GAME_HPP

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <vector>
#include <iostream>
#include <cmath>
#include <fstream>
#include <algorithm>
#include "Paddle.hpp"
#include "Ball.hpp"
#include "Brick.hpp"
#include "Level.hpp"
#include "Bonus.hpp"
#include "Laser.hpp"
#include "utils.hpp"


constexpr int MAX_LEVEL = 10;

extern std::vector<Bonus> bonuses;
extern bool laserActive;
extern std::vector<Laser> lasers;


class Game {
public:
    Game();
    bool init();
    void run();
    void shutdown();
    void releaseBall();
    float currentBallSpeed = BALL_SPEED;
    double lastSpeedAdjustTime = 0;
    void spawnBalls(float x, float y);
    void updateBallSpeed();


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
    ALLEGRO_FONT* bonusFont = nullptr;

    bool running;
    bool redraw;
    int score;
    int lives;

    double lastLaserTime = 0;
    const double laserCooldown = 0.3;

    bool leftPressed = false;
    bool rightPressed = false;
    int levelNumber = 1;

    Paddle paddle;

    std::vector<Ball> balls;

    Level level;

    bool stickyActive = false;
    bool ballStuck = false;
    double stuckStartTime = 0;

};

#endif
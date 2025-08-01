#include "Game.hpp"

// Global variables used across game files
std::vector<Bonus> bonuses;      // List of active bonuses
bool laserActive = false;        // Flag for laser power-up status
std::vector<Laser> lasers;       // List of active lasers

// Constructor: initialize member variables
Game::Game()
        : display(nullptr), eventQueue(nullptr), timer(nullptr),
          font(nullptr), running(false), redraw(false),
          score(0), lives(3), levelNumber(1) {}

// Initialize Allegro, game resources, fonts, and state
bool Game::init() {
    if (!al_init()) return false;
    if (!al_install_keyboard()) return false;
    if (!al_install_mouse()) return false;
    if (!al_init_primitives_addon()) return false;
    if (!al_init_font_addon()) return false;
    if (!al_init_ttf_addon()) return false;

    display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!display) return false;

    bonusFont = al_load_ttf_font("arial.ttf", 12, 0);
    if (!bonusFont) {
        std::cerr << "Error: bonus font missing\n";
        return false;
    }

    font = al_load_ttf_font("arial.ttf", 24, 0);
    if (!font) {
        std::cerr << "Error: main font missing (arial.ttf)\n";
        return false;
    }

    timer = al_create_timer(1.0 / 100);  // 120 FPS
    eventQueue = al_create_event_queue();

    // Register input, timer, and display event sources
    al_register_event_source(eventQueue, al_get_keyboard_event_source());
    al_register_event_source(eventQueue, al_get_mouse_event_source());
    al_register_event_source(eventQueue, al_get_display_event_source(display));
    al_register_event_source(eventQueue, al_get_timer_event_source(timer));

    loadBestScore();
    level.reset(levelNumber);  // Load first level
    running = true;
    redraw = true;

    al_start_timer(timer);  // Start game timer
    return true;
}

// Main game loop
void Game::run() {
    while (running) {
        handleEvents();
        if (redraw && al_is_event_queue_empty(eventQueue)) {
            update();
            render();
            redraw = false;
        }
    }
}

// Clean up resources
void Game::shutdown() {
    if (font) al_destroy_font(font);
    if (timer) al_destroy_timer(timer);
    if (eventQueue) al_destroy_event_queue(eventQueue);
    if (display) al_destroy_display(display);
    if (bonusFont) al_destroy_font(bonusFont);
}

// Process user input and events
void Game::handleEvents() {
    ALLEGRO_EVENT ev;
    while (al_get_next_event(eventQueue, &ev)) {
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            running = false;
        else if (ev.type == ALLEGRO_EVENT_TIMER)
            redraw = true;
        else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_A:
                case ALLEGRO_KEY_Q:
                    leftPressed = true;
                    break;
                case ALLEGRO_KEY_D:
                case ALLEGRO_KEY_P:
                    rightPressed = true;
                    break;
                case ALLEGRO_KEY_ESCAPE:
                    running = false;
                    break;
                case ALLEGRO_KEY_N: // Next level
                    if (levelNumber < MAX_LEVEL) {
                        levelNumber++;
                        level.reset(levelNumber);
                        balls.clear();
                        Ball b;
                        b.reset();
                        balls.push_back(b);
                        score = 0;
                        lives = 3;
                        stickyActive = false;
                        paddle.resetWidth();
                        laserActive = false;
                        ballStuck = false;
                        currentBallSpeed = BALL_SPEED;
                        updateBallSpeed();
                        bonuses.clear();
                    }
                    break;

                case ALLEGRO_KEY_B: // Previous level
                    if (levelNumber > 1) {
                        levelNumber--;
                        level.reset(levelNumber);
                        balls.clear();
                        Ball b;
                        b.reset();
                        balls.push_back(b);
                        score = 0;
                        lives = 3;
                        paddle.resetWidth();
                        stickyActive = false;
                        laserActive = false;
                        ballStuck = false;
                        currentBallSpeed = BALL_SPEED;
                        updateBallSpeed();
                        bonuses.clear();

                    }
                    break;

                case ALLEGRO_KEY_R:
                    bestScore = 0;
                    saveBestScore();
                    break;

                case ALLEGRO_KEY_SPACE:
                    if (laserActive) {
                        // Speed ramp-up mechanic for level 7
                        double now = al_get_time();
                        if (levelNumber == 7 && now - lastSpeedAdjustTime >= 2.0 && currentBallSpeed < BALL_SPEED) {
                            currentBallSpeed = std::min(BALL_SPEED, currentBallSpeed + 0.1f);
                            updateBallSpeed();
                            lastSpeedAdjustTime = now;
                        }
                        Laser left(paddle.getX() + 5, paddle.getY());
                        Laser right(paddle.getX() + paddle.getWidth() - 5, paddle.getY());
                        lasers.push_back(left);
                        lasers.push_back(right);
                    }
                    else if (stickyActive && ballStuck) {
                        releaseBall(); // Release sticky ball
                    }
                    break;
            }
        } else if (ev.type == ALLEGRO_EVENT_KEY_UP) {
            // Stop paddle movement on key release
            switch (ev.keyboard.keycode) {
                case ALLEGRO_KEY_A:
                case ALLEGRO_KEY_Q:
                    leftPressed = false;
                    break;
                case ALLEGRO_KEY_D:
                case ALLEGRO_KEY_P:
                    rightPressed = false;
                    break;
            }
        } else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            paddle.moveTo(ev.mouse.x); // Paddle follows mouse movement
        }
    }
}

// Update all game entities and mechanics
void Game::update() {
    if (leftPressed) paddle.moveLeft();
    if (rightPressed) paddle.moveRight();

    paddle.update();

    for (Laser& laser : lasers) {
        if (laser.active) laser.update();
    }

    // Laser vs Brick collision
    for (Laser& laser : lasers) {
        if (!laser.active) continue;
        for (Brick& brick : level.getBricks()) {
            if (!brick.isAlive()) continue;
            if (brick.getColor() == BrickColor::GOLD) continue;
            float rx = brick.getX();
            float ry = brick.getY();
            float rw = brick.getWidth();
            float rh = brick.getHeight();

            if (laser.x >= rx && laser.x <= rx + rw &&
                laser.y >= ry && laser.y <= ry + rh) {
                brick.destroy();
                score += pointsForColor(brick.getColor());
                laser.active = false;
                break;
            }
        }
    }

    // Handle sticky ball logic
    if (stickyActive && ballStuck && !balls.empty()) {
        balls[0].setDX(0);
        balls[0].setDY(0);
        balls[0].setX(paddle.getX() + paddle.getWidth() / 2);
        balls[0].setY(paddle.getY() - BALL_SIZE);

        if (al_get_time() - stuckStartTime >= 3.0) {
            releaseBall(); // Auto-release after delay
        }
    } else {
        for (Ball& b : balls) b.update();
    }

    checkCollisions();

    // Bonus collision with paddle
    for (Bonus& b : bonuses) {
        if (!b.active) continue;
        b.update();

        float bonusRadius = 10.0f;
        float bonusLeft = b.x - bonusRadius;
        float bonusRight = b.x + bonusRadius;
        float bonusTop = b.y - bonusRadius;
        float bonusBottom = b.y + bonusRadius;

        float paddleLeft = paddle.getX();
        float paddleRight = paddle.getX() + paddle.getWidth();
        float paddleTop = paddle.getY();
        float paddleBottom = paddle.getY() + paddle.getHeight();

        bool caught = bonusRight >= paddleLeft && bonusLeft <= paddleRight &&
                      bonusBottom >= paddleTop && bonusTop <= paddleBottom;

        if (caught) {
            bool interruptionActive = (balls.size() > 1); // Don't apply if multi-ball

            if (!interruptionActive) {
                stickyActive = false;
                laserActive = false;
                paddle.resetWidth();

                if (levelNumber != 7) {
                    currentBallSpeed = BALL_SPEED;
                    updateBallSpeed();
                }
            }

            // Apply bonus effects
            if (b.type == 'l' && !interruptionActive) {
                laserActive = true;
            } else if (b.type == 'a' && !interruptionActive) {
                paddle.setWidth(paddle.getWidth() * 1.5f);
            } else if (b.type == 'c' && !interruptionActive) {
                stickyActive = true;
            } else if (b.type == 'r' && levelNumber == 7 && !interruptionActive) {
                currentBallSpeed = std::max(0.5f, currentBallSpeed - 0.5f);
                updateBallSpeed();
            } else if (b.type == 'i'  && !interruptionActive) {
                spawnBalls(paddle.getX() + paddle.getWidth() / 2, paddle.getY() - BALL_SIZE);
            }
            else if (b.type == 'j'  && !interruptionActive) {
                lives++;
            }


            b.active = false;
        }

    }

    // Remove inactive lasers and out-of-bounds balls
    lasers.erase(std::remove_if(lasers.begin(), lasers.end(),
                                [](const Laser& l) { return !l.active; }),
                 lasers.end());

    balls.erase(std::remove_if(balls.begin(), balls.end(),
                               [](const Ball& b) { return b.getY() > SCREEN_HEIGHT; }),
                balls.end());

    // Handle life loss and level clear
    if (balls.empty()) {
        lives--;
        if (lives <= 0) gameOver(false);
        else {
            Ball b;
            b.reset();
            balls.push_back(b);
            updateBallSpeed();
        }
    }


    if (level.isCleared()) {
        if (levelNumber < MAX_LEVEL) {
            // 🎉 Afficher message de victoire intermédiaire
            al_clear_to_color(al_map_rgb(0, 0, 0));
            if (font) {
                al_draw_textf(font, al_map_rgb(0, 255, 0), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2,
                              ALLEGRO_ALIGN_CENTER, "LEVEL CLEARED!");
                al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40,
                             ALLEGRO_ALIGN_CENTER, "Press any key to continue...");
            }
            al_flip_display();

            // Attendre appui sur une touche
            ALLEGRO_EVENT ev;
            while (true) {
                al_wait_for_event(eventQueue, &ev);
                if (ev.type == ALLEGRO_EVENT_KEY_DOWN || ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
                    break;
            }

            levelNumber++;
            level.reset(levelNumber);
            balls.clear();
            Ball b;
            b.reset();
            balls.push_back(b);
            lives = 3;
            score = 0;
            laserActive = false;
            stickyActive = false;
            ballStuck = false;
            currentBallSpeed = BALL_SPEED;
            updateBallSpeed();
            bonuses.clear();
        } else {
            gameOver(true);  // Fin du jeu
        }
    }


}

// Render all game elements
void Game::render() {
    al_clear_to_color(al_map_rgb(0, 0, 0)); // Clear screen

    paddle.draw();
    for (const Ball& b : balls)
        b.draw();
    for (const Bonus& b : bonuses) {
        if (b.active) b.draw(bonusFont);
    }

    for (const Laser& laser : lasers) {
        if (laser.active) laser.draw();
    }

    level.draw(bonusFont);

    if (font) {
        al_draw_textf(font, al_map_rgb(255, 0, 0), SCREEN_WIDTH / 2, 10, ALLEGRO_ALIGN_CENTER,
                      "Niveau: %d   |   Best Score: %d", levelNumber, bestScore);

        al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH - 120, 10, 0, "Vies: %d", lives);

    }
    al_flip_display();
}

// Ball & Brick collision detection
void Game::checkCollisions() {
    for (Ball& ball : balls) {
        float bx = ball.getX();
        float by = ball.getY();

        // Paddle collision
        if (bx + BALL_SIZE > paddle.getX() && bx < paddle.getX() + paddle.getWidth() &&
            by + BALL_SIZE > paddle.getY() && by < paddle.getY() + paddle.getHeight()) {

            float x = bx - paddle.getX();
            float angle = 30 + 120 * (1.0f - x / paddle.getWidth()); // Angle based on impact point
            float rad = angle * ALLEGRO_PI / 180.0;
            float dx = cos(rad), dy = -sin(rad);

            // Normalize vector
            float norm = sqrt(dx * dx + dy * dy);
            dx /= norm;
            dy /= norm;

            if (stickyActive && balls.size() == 1) {
                ballStuck = true;
                stuckStartTime = al_get_time();
            } else {
                ball.setDX(dx * currentBallSpeed);
                ball.setDY(dy * currentBallSpeed);
            }
        }

        // Brick collision
        for (Brick& brick : level.getBricks()) {
            if (!brick.isAlive()) continue;

            float rx = brick.getX();
            float ry = brick.getY();
            float rw = brick.getWidth();
            float rh = brick.getHeight();

            if (bx + BALL_SIZE > rx && bx < rx + rw &&
                by + BALL_SIZE > ry && by < ry + rh) {

                if (!brick.isIndestructible()) {
                    brick.hit();
                    if (!brick.isAlive()) {
                        score += pointsForColor(brick.getColor());
                        if (brick.getBonus() != '\0' && balls.size() == 1) {
                            bonuses.emplace_back(rx + rw / 2, ry + rh, brick.getBonus());
                        }
                    }
                }

                // Determine collision side for bounce logic
                float overlapLeft = (bx + BALL_SIZE) - rx;
                float overlapRight = (rx + rw) - bx;
                float overlapTop = (by + BALL_SIZE) - ry;
                float overlapBottom = (ry + rh) - by;

                bool fromLeft = std::abs(overlapLeft) < std::abs(overlapRight);
                bool fromTop = std::abs(overlapTop) < std::abs(overlapBottom);

                float minOverlapX = fromLeft ? overlapLeft : overlapRight;
                float minOverlapY = fromTop ? overlapTop : overlapBottom;

                if (std::abs(minOverlapX) < std::abs(minOverlapY))
                    ball.bounceHorizontal();
                else
                    ball.bounceVertical();

                break;
            }
        }
    }
}

// Return score value based on brick color
int Game::pointsForColor(BrickColor color) {
    switch (color) {
        case BrickColor::DEFAULT:   return 1;
        case BrickColor::WHITE:     return 50;
        case BrickColor::ORANGE:    return 60;
        case BrickColor::CYAN:      return 70;
        case BrickColor::GREEN:     return 80;
        case BrickColor::RED:       return 90;
        case BrickColor::BLUE:      return 100;
        case BrickColor::MAGENTA:   return 110;
        case BrickColor::YELLOW:    return 120;
        case BrickColor::SILVER:    return 200;
        case BrickColor::GOLD:      return 0;
    }
    return 0;
}

// Display victory or game over screen
void Game::gameOver(bool won) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    const char* msg = won ? "VICTORY!" : "GAME OVER ";
    if (font) {
        al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "%s\nScore: %d", msg, score);
        al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Press any key...");
    }
    al_flip_display();

    ALLEGRO_EVENT ev;
    while (true) {
        al_wait_for_event(eventQueue, &ev);
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN || ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            break;
    }

    if (score > bestScore) {
        bestScore = score;
        saveBestScore();
    }

    // Reset game state
    score = 0;
    lives = 3;
    balls.clear();
    Ball b;
    b.reset();
    balls.push_back(b);
    levelNumber = 1;
    level.reset(levelNumber);
    bonuses.clear();
}

// Load best score from file
void Game::loadBestScore() {
    std::ifstream in("best_score.txt");
    if (in) in >> bestScore;
}

// Save best score to file
void Game::saveBestScore() {
    std::ofstream out("best_score.txt");
    if (out) out << bestScore;
}

// Release a stuck ball from the paddle
void Game::releaseBall() {
    ballStuck = false;
    if (!balls.empty()) {
        balls[0].setDX(0.0f * BALL_SPEED);
        balls[0].setDY(-1.0f * BALL_SPEED);
    }
}

// Normalize ball speed vectors to match currentBallSpeed
void Game::updateBallSpeed() {
    for (Ball& b : balls) {
        float dx = b.getDX();
        float dy = b.getDY();
        float norm = std::sqrt(dx * dx + dy * dy);
        if (norm > 0.01f) {
            b.setDX((dx / norm) * currentBallSpeed);
            b.setDY((dy / norm) * currentBallSpeed);
        }
    }
}

// Spawn 3 balls in a fan pattern
void Game::spawnBalls(float x, float y) {
    balls.clear();
    for (int i = 0; i < 3; ++i) {
        Ball b;
        b.setX(x);
        b.setY(y);
        float angle = ALLEGRO_PI / 4 + i * (ALLEGRO_PI / 8);  // 45°, 67.5°, 90°
        float dx = std::cos(angle);
        float dy = -std::sin(angle);
        b.setDX(dx * BALL_SPEED);
        b.setDY(dy * BALL_SPEED);
        balls.push_back(b);
    }
}
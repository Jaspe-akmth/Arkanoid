#include "Game.hpp"
#include "utils.hpp"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include <iostream>
#include <cmath>
#include <fstream>
#include "Game.hpp"
#include <algorithm>


std::vector<Bonus> bonuses;
bool laserActive = false;
std::vector<Laser> lasers;

Game::Game()
        : display(nullptr), eventQueue(nullptr), timer(nullptr),
          font(nullptr), running(false), redraw(false),
          score(0), lives(3), levelNumber(1) {}  // ✅ Ici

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
        std::cerr << "Erreur : police bonus manquante\n";
        return false;
    }


    font = al_load_ttf_font("arial.ttf", 24, 0);
    if (!font) {
        std::cerr << "Erreur : police manquante (arial.ttf)\n";
        return false;
    }

    timer = al_create_timer(1.0 / 120);
    eventQueue = al_create_event_queue();

    al_register_event_source(eventQueue, al_get_keyboard_event_source());
    al_register_event_source(eventQueue, al_get_mouse_event_source());  // <- ici
    al_register_event_source(eventQueue, al_get_display_event_source(display));
    al_register_event_source(eventQueue, al_get_timer_event_source(timer));

    loadBestScore();
    level.reset(levelNumber);  // ← affichera bon style dès le début
    running = true;
    redraw = true;

    al_start_timer(timer);
    return true;

}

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

void Game::shutdown() {
    if (font) al_destroy_font(font);
    if (timer) al_destroy_timer(timer);
    if (eventQueue) al_destroy_event_queue(eventQueue);
    if (display) al_destroy_display(display);
    if (bonusFont) al_destroy_font(bonusFont);

}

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
                case ALLEGRO_KEY_N:
                    if (levelNumber < MAX_LEVEL) {
                        levelNumber++;
                        level.reset(levelNumber);
                        ball.reset();
                        score = 0;
                        lives = 3;
                        stickyActive = false;
                        laserActive = false;
                        ballStuck = false;
                        currentBallSpeed = BALL_SPEED;
                        updateBallSpeed();

                    }
                    break;


                case ALLEGRO_KEY_B:
                    if (levelNumber > 1) {
                        levelNumber--;
                        level.reset(levelNumber);
                        ball.reset();
                        score = 0;
                        lives = 3;
                        stickyActive = false;
                        laserActive = false;
                        ballStuck = false;
                        currentBallSpeed = BALL_SPEED;
                        updateBallSpeed();

                    }
                    break;


                case ALLEGRO_KEY_R:
                    bestScore = 0;
                    saveBestScore();
                    break;

                case ALLEGRO_KEY_SPACE:
                    if (laserActive) {
                        double now = al_get_time();
                        if (levelNumber == 7 && now - lastSpeedAdjustTime >= 2.0 && currentBallSpeed < BALL_SPEED) {
                            currentBallSpeed = std::min(BALL_SPEED, currentBallSpeed + 0.1f);
                            updateBallSpeed();
                            lastSpeedAdjustTime = now;
                        }

                    }
                    else if (stickyActive && ballStuck) {
                        releaseBall();
                    }

                    break;



            }
        } else if (ev.type == ALLEGRO_EVENT_KEY_UP) {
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
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            paddle.moveTo(ev.mouse.x);
        }

    }
}

void Game::update() {
    if (leftPressed) paddle.moveLeft();
    if (rightPressed) paddle.moveRight();

    paddle.update();

    // 🔁 Mise à jour des lasers
    for (Laser& laser : lasers) {
        if (laser.active) laser.update();
    }

    // 💥 Collision laser / briques
    for (Laser& laser : lasers) {
        if (!laser.active) continue;

        for (Brick& brick : level.getBricks()) {
            if (!brick.isAlive()) continue;
            if (brick.getColor() == BrickColor::WHITE) continue;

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

    // 🎾 Si balle collée à la raquette (bonus catch actif)
    if (stickyActive && ballStuck) {
        ball.setDX(0);
        ball.setDY(0);
        ball.setX(paddle.getX() + paddle.getWidth() / 2);
        ball.setY(paddle.getY() - BALL_SIZE);

        // Relâche automatique après 3 secondes
        if (al_get_time() - stuckStartTime >= 3.0) {
            releaseBall();
        }
    } else {
        // Sinon comportement normal
        ball.update();
    }

    // 🧱 Détection classique + bonus
    checkCollisions();

    // 🎁 Gestion des bonus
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
            // ⚠️ Désactiver tous les autres bonus actifs avant d'en appliquer un nouveau
            stickyActive = false;
            laserActive = false;
            paddle.resetWidth();

            // ⛔️ Ne réinitialise pas la vitesse si on est au niveau 7
            if (levelNumber != 7) {
                currentBallSpeed = BALL_SPEED;
                updateBallSpeed();
            }


            if (b.type == 'l') {
                laserActive = true;
            } else if (b.type == 'a') {
                paddle.setWidth(paddle.getWidth() * 1.5f);
            } else if (b.type == 'c') {  // capsule verte
                stickyActive = true;
            }
            else if (b.type == 'r' && levelNumber == 7) {
                currentBallSpeed = std::max(0.5f, currentBallSpeed - 0.5f);
                updateBallSpeed();
            }


            b.active = false;
        }
    }

    // 💥 Balle tombée
    if (!ballStuck && ball.getY() > SCREEN_HEIGHT) {
        lives--;
        if (lives <= 0)
            gameOver(false);
        else {
            ball.reset();
            if (levelNumber != 7) {
                currentBallSpeed = BALL_SPEED;
                updateBallSpeed();
            }
        }
    }


    // 🧹 Nettoyage des lasers inactifs
    lasers.erase(std::remove_if(lasers.begin(), lasers.end(),
                                [](const Laser& l) { return !l.active; }),
                 lasers.end());

    // 🎯 Niveau terminé ?
    if (level.isCleared()) {
        gameOver(true);
    }
}


void Game::render() {


    al_clear_to_color(al_map_rgb(0, 0, 0));  // <-- AJOUTE CECI tout en haut



    paddle.draw();
    ball.draw();
    for (const Bonus& b : bonuses) {
        if (b.active) b.draw(bonusFont);
    }


    for (const Laser& laser : lasers) {
        if (laser.active) laser.draw();
    }


    level.draw(bonusFont);


    // Affichage score et vies
    if (font) {
        al_draw_textf(font, al_map_rgb(255, 255, 0), SCREEN_WIDTH / 2, 40, ALLEGRO_ALIGN_CENTER, "Best: %d", bestScore);

        al_draw_textf(font, al_map_rgb(255, 255, 255), 10, 10, 0, "Score: %d", score);
        al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH - 120, 10, 0, "Vies: %d", lives);
        al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, 10, ALLEGRO_ALIGN_CENTER, "Niveau: %d",
                      levelNumber);
    }
    al_flip_display();
}

void Game::checkCollisions() {
    // 🎾 Collision balle / raquette
    float bx = ball.getX();
    float by = ball.getY();
    float px = paddle.getX();
    float py = paddle.getY();
    float pw = paddle.getWidth();
    float ph = paddle.getHeight();

    if (bx + BALL_SIZE > px && bx < px + pw &&
        by + BALL_SIZE > py && by < py + ph) {

        float x = bx - px;  // distance entre bord gauche et la balle
        float alpha = 30 + 120 * (1.0f - x / pw);
        float rad = alpha * ALLEGRO_PI / 180.0;

        float dx = cos(rad);
        float dy = -sin(rad);

        float norm = sqrt(dx * dx + dy * dy);
        dx /= norm;
        dy /= norm;

        if (stickyActive) {
            ballStuck = true;
            stuckStartTime = al_get_time();
        } else {
            ball.setDX(dx * currentBallSpeed);
            ball.setDY(dy * currentBallSpeed);

        }

    }

    // 🧱 Collision balle / briques
    for (Brick& brick : level.getBricks()) {
        if (!brick.isAlive()) continue;

        float bx2 = ball.getX();
        float by2 = ball.getY();
        float rx = brick.getX();
        float ry = brick.getY();
        float rw = brick.getWidth();
        float rh = brick.getHeight();

        if (bx2 + BALL_SIZE > rx && bx2 < rx + rw &&
            by2 + BALL_SIZE > ry && by2 < ry + rh) {

            if (!brick.isIndestructible()) {
                brick.hit();

                if (!brick.isAlive()) {
                    score += pointsForColor(brick.getColor());

                    if (brick.getBonus() != '\0') {
                        bonuses.emplace_back(
                                brick.getX() + brick.getWidth() / 2,
                                brick.getY() + brick.getHeight(),
                                brick.getBonus());
                    }
                }
            }

            float overlapLeft = (bx2 + BALL_SIZE) - rx;
            float overlapRight = (rx + rw) - bx2;
            float overlapTop = (by2 + BALL_SIZE) - ry;
            float overlapBottom = (ry + rh) - by2;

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

int Game::pointsForColor(BrickColor color) {
    switch (color) {
        case BrickColor::DEFAULT:   return 1;
        case BrickColor::WHITE:   return 50;
        case BrickColor::ORANGE:  return 60;
        case BrickColor::CYAN:    return 70;
        case BrickColor::GREEN:   return 80;
        case BrickColor::RED:     return 90;
        case BrickColor::BLUE:    return 100;
        case BrickColor::MAGENTA: return 110;
        case BrickColor::YELLOW:  return 120;
        case BrickColor::SILVER: return 200;
        case BrickColor::GOLD: return 0;
    }
    return 0;
}


void Game::gameOver(bool won) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    const char* msg = won ? "VICTOIRE !" : "GAME OVER";
    if (font) {
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "%s\nScore: %d", msg, score);
    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Appuyez sur une touche...");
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

    score = 0;
    lives = 3;
    ball.reset();
    levelNumber = 1;
    level.reset(levelNumber);

}


void Game::loadBestScore() {
    std::ifstream in("best_score.txt");
    if (in) in >> bestScore;
}

void Game::saveBestScore() {
    std::ofstream out("best_score.txt");
    if (out) out << bestScore;
}

void Game::releaseBall() {
    ballStuck = false;
    float dx = 0.0f;     // 🔁 PAS DE DÉVIATION LATÉRALE
    float dy = -1.0f;    // 🔼 VERS LE HAUT

    ball.setDX(dx * BALL_SPEED);
    ball.setDY(dy * BALL_SPEED);
}

void Game::updateBallSpeed() {
    float dx = ball.getDX();
    float dy = ball.getDY();
    float norm = std::sqrt(dx * dx + dy * dy);

    if (norm > 0.01f) {
        ball.setDX((dx / norm) * currentBallSpeed);
        ball.setDY((dy / norm) * currentBallSpeed);
    }
}



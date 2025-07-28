#include "Game.hpp"
#include "utils.hpp"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include <iostream>
#include <cmath>


Game::Game()
        : display(nullptr), eventQueue(nullptr), timer(nullptr),
          font(nullptr), running(false), redraw(false), score(0), lives(3) {}

bool Game::init() {
    if (!al_init()) return false;
    if (!al_install_keyboard()) return false;
    if (!al_install_mouse()) return false;
    if (!al_init_primitives_addon()) return false;
    if (!al_init_font_addon()) return false;
    if (!al_init_ttf_addon()) return false;

    display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!display) return false;

    font = al_load_ttf_font("arial.ttf", 24, 0);
    if (!font) {
        std::cerr << "Erreur : police manquante (arial.ttf)\n";
        return false;
    }

    timer = al_create_timer(1.0 / 60);
    eventQueue = al_create_event_queue();

    al_register_event_source(eventQueue, al_get_keyboard_event_source());
    al_register_event_source(eventQueue, al_get_mouse_event_source());  // <- ici
    al_register_event_source(eventQueue, al_get_display_event_source(display));
    al_register_event_source(eventQueue, al_get_timer_event_source(timer));

    running = true;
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
                    level.reset();
                    ball.reset();
                    score = 0;
                    levelNumber++; // 🔁 Avancer d’un niveau
                    break;

                case ALLEGRO_KEY_B:
                    level.reset();
                    ball.reset();
                    score = 0;
                    if (levelNumber > 1) levelNumber--; // 🔁 Reculer (sans descendre sous 1)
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
    ball.update();
    checkCollisions();

    if (ball.getY() > SCREEN_HEIGHT) {
        lives--;
        if (lives <= 0)
            gameOver(false);
        else
            ball.reset();
    }

    if (level.isCleared()) {
        gameOver(true);
    }
}

void Game::render() {
    al_clear_to_color(al_map_rgb(0, 0, 0));

    paddle.draw();
    ball.draw();
    level.draw();

    // Affichage score et vies
    al_draw_textf(font, al_map_rgb(255, 255, 255), 10, 10, 0, "Score: %d", score);
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH - 120, 10, 0, "Vies: %d", lives);
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, 10, ALLEGRO_ALIGN_CENTER, "Niveau: %d", levelNumber);

    al_flip_display();
}

void Game::checkCollisions() {
    // collision balle / raquette
    float bx = ball.getX();
    float by = ball.getY();
    float px = paddle.getX();
    float py = paddle.getY();
    float pw = paddle.getWidth();
    float ph = paddle.getHeight();

    if (bx + BALL_SIZE > px && bx < px + pw && by + BALL_SIZE > py && by < py + ph) {
        float x = bx - px;  // distance entre le bord gauche de la raquette et la balle
        float alpha = 30 + 120 * (1.0f - x / pw); // en degrés
        float rad = alpha * ALLEGRO_PI / 180.0;

        float dx = cos(rad);
        float dy = -sin(rad);

        float norm = sqrt(dx * dx + dy * dy);
        dx /= norm;
        dy /= norm;

        ball.setDX(dx * BALL_SPEED);
        ball.setDY(dy * BALL_SPEED);
    }


    // collision balle / briques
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
            brick.destroy();
            score++;
            ball.bounceVertical();
            break;
        }
    }
}

void Game::gameOver(bool won) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    const char* msg = won ? "VICTOIRE !" : "GAME OVER";
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "%s\nScore: %d", msg, score);
    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Appuyez sur une touche...");
    al_flip_display();

    ALLEGRO_EVENT ev;
    while (true) {
        al_wait_for_event(eventQueue, &ev);
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN || ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            break;
    }

    score = 0;
    lives = 3;
    ball.reset();
    level = Level(); // recharger les briques
}

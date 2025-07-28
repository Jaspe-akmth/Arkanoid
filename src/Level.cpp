#include "Level.hpp"
#include "utils.hpp"

Level::Level() {
    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;
            bricks.emplace_back(x, y);
        }
    }
}

void Level::reset() {
    bricks.clear();
    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;
            bricks.emplace_back(x, y);
        }
    }
}


void Level::draw() const {
    for (const auto& brick : bricks)
        brick.draw();
}

std::vector<Brick>& Level::getBricks() {
    return bricks;
}

bool Level::isCleared() const {
    for (const auto& brick : bricks)
        if (brick.isAlive()) return false;
    return true;
}

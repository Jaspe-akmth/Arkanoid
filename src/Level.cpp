#include "Level.hpp"
#include "utils.hpp"
#include <cstdlib>  // pour rand()


Level::Level() {
    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;
            bricks.emplace_back(x, y);
        }
    }
}

BrickColor randomColor() {
    int i = rand() % 8;
    return static_cast<BrickColor>(i);
}

void Level::reset(int levelNumber) {
    bricks.clear();

    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;

            // Niveau 1 : toutes blanches
            if (levelNumber == 1) {
                bricks.emplace_back(x, y, BrickColor::DEFAULT);
            }

                // Niveau 2 : damier bleu/rouge
            else if (levelNumber == 2) {
                int colorCount = 8;
                int total = BRICK_ROWS * BRICK_COLS;
                int colorIndex = 0;

                for (int i = 0; i < total; ++i) {
                    float x = (i % BRICK_COLS) * BRICK_WIDTH;
                    float y = (i / BRICK_COLS) * BRICK_HEIGHT + 50;

                    BrickColor color = static_cast<BrickColor>(colorIndex + 1); // +1 to skip DEFAULT
                    bricks.emplace_back(x, y, color);

                    colorIndex = (colorIndex + 1) % colorCount;
                }
            }


                // Niveau 3 : lignes par couleur
            else if (levelNumber == 3) {
                BrickColor c = static_cast<BrickColor>(row % 8);
                Brick brick(x, y, c);
                if (row == BRICK_ROWS - 1 && col == BRICK_COLS / 2) {
                    brick.setBonus('l');
                }

                bricks.push_back(brick);
            }


                // Niveau 4 : blocs au centre
            else if (levelNumber == 4) {
                if (row >= 2 && row <= 5 && col >= 3 && col <= 10) {
                    BrickColor c = static_cast<BrickColor>((col + row) % 8);
                    Brick brick(x, y, c);

                    if (row == 5 && col == 6) {  // centre bas du bloc
                        brick.setBonus('a');
                    }

                    bricks.push_back(brick);
                }

            }

                // Niveau 5 : lignes inversées
            else if (levelNumber == 5) {
                BrickColor c = static_cast<BrickColor>((7 - row) % 8);
                bricks.emplace_back(x, y, c);
            }
        }
    }
}




void Level::draw(ALLEGRO_FONT* bonusFont) const {
    for (const auto& brick : bricks)
        brick.draw(bonusFont);
}



std::vector<Brick>& Level::getBricks() {
    return bricks;
}

bool Level::isCleared() const {
    for (const auto& brick : bricks)
        if (brick.isAlive()) return false;
    return true;
}

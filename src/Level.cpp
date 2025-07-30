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
                int colorIndex = (row + col) % 8;
                BrickColor color = static_cast<BrickColor>((colorIndex + 1) % 8);  // éviter DEFAULT
                bricks.emplace_back(x, y, color);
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

            else if (levelNumber == 5) {


                if ((row + col) % 2 == 0) {
                    Brick brick(x, y, BrickColor::SILVER);
                    brick.setHitCount(2);
                    bricks.push_back(brick);
                } else {
                    Brick brick(x, y, BrickColor::GOLD);
                    bricks.push_back(brick);
                }
            }
            else if (levelNumber == 6) {
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                // BONUS 'c' dans une brique verte au centre de la dernière ligne
                if (row == BRICK_ROWS - 1 && col == BRICK_COLS / 2) {
                    brick = Brick(x, y, BrickColor::GREEN);
                    brick.setHitCount(1);
                    brick.setBonus('c');
                }

                bricks.push_back(brick);
            }

            else if (levelNumber == 7) {
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                // BONUS 'r' dans 5 briques ORANGE sur la dernière ligne (cols 4 à 8)
                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::ORANGE);
                    brick.setHitCount(1);
                    brick.setBonus('r');
                }

                bricks.push_back(brick);
            }
            else if (levelNumber == 8) {
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                // BONUS 'i' dans 5 briques CYAN sur la dernière ligne (cols 4 à 8)
                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::CYAN);
                    brick.setHitCount(1);
                    brick.setBonus('i');
                }

                bricks.push_back(brick);
            }
            else if (levelNumber == 9) {
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                // Capsule 'j' dans 5 briques grises sur la dernière ligne
                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::WHITE); // visuellement gris-blanc
                    brick.setHitCount(1);
                    brick.setBonus('j');
                }

                bricks.push_back(brick);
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

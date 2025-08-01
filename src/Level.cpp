#include "Level.hpp"

// Constructor: initialize a default level layout with basic bricks
Level::Level() {
    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;       // Offset from the top for spacing
            bricks.emplace_back(x, y);               // Create a brick with default color
        }
    }
}

// Utility function: generate a random BrickColor
BrickColor randomColor() {
    int i = rand() % 8;                              // Random integer between 0 and 7
    return static_cast<BrickColor>(i);              // Cast it to a BrickColor enum
}

// Reset the level with different patterns based on the level number
void Level::reset(int levelNumber) {
    bricks.clear();
    int bonusIndex = 0;
// Remove all existing bricks

    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;

            if (levelNumber == 1) {
                // All bricks with default color
                bricks.emplace_back(x, y, BrickColor::DEFAULT);
            }

            else if (levelNumber == 2) {
                // Bricks with color varying by row and column
                int colorIndex = (row + col) % 8;
                BrickColor color = static_cast<BrickColor>((colorIndex + 1) % 8);
                bricks.emplace_back(x, y, color);
            }

            else if (levelNumber == 3) {
                BrickColor c = static_cast<BrickColor>(row % 8);
                Brick brick(x, y, c);

                // Bonus laser sur 3 briques du bas
                if (row == BRICK_ROWS - 1 && (col == BRICK_COLS / 2 || col == 3 || col == 10)) {
                    brick.setBonus('l');
                }

                bricks.push_back(brick);
            }


            else if (levelNumber == 4) {
                // Inner block with colored bricks and a bonus in the center
                if (row >= 2 && row <= 5 && col >= 3 && col <= 10) {
                    BrickColor c = static_cast<BrickColor>((col + row) % 8);
                    Brick brick(x, y, c);

                    if (row == 5 && col == 6) {       // Bottom center of the block
                        brick.setBonus('a');          // Set bonus
                    }
                    bricks.push_back(brick);
                }
            }

            else if (levelNumber == 5) {
                // Checkerboard pattern with silver and gold bricks
                if ((row + col) % 2 == 0) {
                    Brick brick(x, y, BrickColor::SILVER);
                    brick.setHitCount(2);             // Silver bricks need 2 hits
                    bricks.push_back(brick);
                } else {
                    Brick brick(x, y, BrickColor::GOLD); // Gold bricks
                    bricks.push_back(brick);
                }
            }

            else if (levelNumber == 6) {
                // Colored bricks, with one bonus brick at the center bottom
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                if (row == BRICK_ROWS - 1 && col == BRICK_COLS / 2) {
                    brick = Brick(x, y, BrickColor::GREEN);
                    brick.setHitCount(1);
                    brick.setBonus('c');               // Bonus
                }

                bricks.push_back(brick);
            }

            else if (levelNumber == 7) {
                // Colored bricks, several in last row with bonus 'r'
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::ORANGE);
                    brick.setHitCount(1);
                    brick.setBonus('r');               // Bonus
                }

                bricks.push_back(brick);
            }

            else if (levelNumber == 8) {
                // Bonus bricks in bottom center with bonus 'i'
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::CYAN);
                    brick.setHitCount(1);
                    brick.setBonus('i');               // Bonus
                }

                bricks.push_back(brick);
            }

            else if (levelNumber == 9) {
                // Bonus bricks in bottom center with bonus 'j'
                BrickColor color = static_cast<BrickColor>((row + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick = Brick(x, y, BrickColor::WHITE);
                    brick.setHitCount(1);
                    brick.setBonus('j');               // Bonus
                }
                bricks.push_back(brick);
            }
            else if (levelNumber == 10) {
                // Niveau 10 : toutes les couleurs + chaque bonus 5 fois (30 bonus)
                static const char bonusesList[] = {
                        'l','l','l','l','l',  // Laser
                        'a','a','a','a','a',  // Agrandissement
                        'c','c','c','c','c',  // Collant
                        'r','r','r','r','r',  // Ralentissement
                        'i','i','i','i','i',  // Interruption
                        'j','j','j','j','j'   // Vie supplémentaire
                };
                static const int bonusCount = sizeof(bonusesList) / sizeof(bonusesList[0]);

                BrickColor color = static_cast<BrickColor>(((row + col) % 8) + 2);  // ORANGE à YELLOW
                Brick brick(x, y, color);
                brick.setHitCount(1);

                // Répartir les 30 bonus : un toutes les 4 briques environ
                if ((row * BRICK_COLS + col) % 4 == 0 && bonusIndex < bonusCount) {
                    brick.setBonus(bonusesList[bonusIndex]);
                    bonusIndex++;
                }

                // SILVER (2 coups)
                if (row == 1 && col == 1) {
                    brick = Brick(x, y, BrickColor::SILVER);
                    brick.setHitCount(2);
                }

                    // GOLD (indestructible)
                else if (row == 1 && col == 12) {
                    brick = Brick(x, y, BrickColor::GOLD);
                }

                bricks.push_back(brick);
            }




        }
    }
}

// Draw all bricks using the specified font for bonuses
void Level::draw(ALLEGRO_FONT* bonusFont) const {
    for (const auto& brick : bricks)
        brick.draw(bonusFont);
}

// Return a reference to the vector of bricks
std::vector<Brick>& Level::getBricks() {
    return bricks;
}

// Check if all bricks have been destroyed (not alive)
bool Level::isCleared() const {
    for (const auto& brick : bricks) {
        if (brick.isAlive() && !brick.isIndestructible())
            return false;
    }
    return true;
}

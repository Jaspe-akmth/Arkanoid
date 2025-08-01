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
                // Alternating pattern, with 5 'l' bonuses on last row
                BrickColor c = static_cast<BrickColor>((row * 3 + col) % 8);
                Brick brick(x, y, c);
                if (row == BRICK_ROWS - 1 && col >= 4 && col <= 8) {
                    brick.setBonus('l'); // 5 bonuses
                }
                bricks.push_back(brick);
            }



            else if (levelNumber == 4) {
                // Zigzag inner block with bonuses
                if ((row + col) % 2 == 0 && row >= 2 && row <= 5 && col >= 3 && col <= 10) {
                    BrickColor c = static_cast<BrickColor>((col * 2 - row) % 8);
                    Brick brick(x, y, c);

                    if (row == 5 && col >= 4 && col <= 8) {
                        brick.setBonus('a');  // 5 'a' bonuses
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
                // Diagonal pattern with 5 'c' bonuses on last row
                BrickColor color = static_cast<BrickColor>((row * 2 + col) % 8);
                Brick brick(x, y, color);
                brick.setHitCount(1);

                if (row == BRICK_ROWS - 1 && col >= 3 && col <= 7) {
                    brick.setBonus('c');  // 5 bonuses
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
                // Expanded diamond with lots of 'i' bonuses (interruption) on cyan bricks
                int centerCol = BRICK_COLS / 2;
                int diamondHeight = 4;

                if (abs(col - centerCol) <= diamondHeight - abs(row - 3)) {
                    BrickColor color = static_cast<BrickColor>((row + col * 2) % 8);
                    Brick brick(x, y, color);
                    brick.setHitCount(1);

                    // Flood bottom half with cyan + 'i' bonuses
                    if (row >= BRICK_ROWS - 3 && col % 2 == 0) {
                        brick = Brick(x, y, BrickColor::CYAN);
                        brick.setHitCount(1);
                        brick.setBonus('i');
                    }

                    // Add even more in the exact last row
                    if (row == BRICK_ROWS - 1) {
                        brick = Brick(x, y, BrickColor::CYAN);
                        brick.setHitCount(1);
                        brick.setBonus('i');
                    }

                    bricks.push_back(brick);
                }
            }






            else if (levelNumber == 9) {
                // Spiral pattern with many 'j' bonuses on white bricks in the last two rows
                int layer = std::min(
                        std::min(row, BRICK_ROWS - 1 - row),
                        std::min(col, BRICK_COLS - 1 - col)
                );

                if (layer % 2 == 0 && (row + col) % 2 == 0) {
                    BrickColor color = static_cast<BrickColor>((row * 3 + col * 2) % 8);
                    Brick brick(x, y, color);
                    brick.setHitCount(1);

                    // Place many 'j' (extra life) bonuses on white bricks in bottom rows
                    if ((row == BRICK_ROWS - 1 || row == BRICK_ROWS - 2) && col % 2 == 1) {
                        brick = Brick(x, y, BrickColor::WHITE);
                        brick.setHitCount(1);
                        brick.setBonus('j');
                    }

                    bricks.push_back(brick);
                }
            }



            else if (levelNumber == 10) {
                static const char bonusesList[] = {
                        'l','l','l','l','l',
                        'a','a','a','a','a',
                        'c','c','c','c','c',
                        'r','r','r','r','r',
                        'i','i','i','i','i',
                        'j','j','j','j','j'
                };
                static const int bonusCount = sizeof(bonusesList) / sizeof(bonusesList[0]);

                BrickColor color = static_cast<BrickColor>(((row + col) % 8) + 2);  // par défaut

                // Bonus forcé dans une brique bien colorée
                int index = row * BRICK_COLS + col;
                if (index % 4 == 0 && bonusIndex < bonusCount) {
                    char b = bonusesList[bonusIndex];

                    // Choisir la bonne couleur pour le bonus
                    if (b == 'a') color = BrickColor::BLUE;
                    else if (b == 'c') color = BrickColor::GREEN;
                    else if (b == 'r') color = BrickColor::ORANGE;
                    else if (b == 'i') color = BrickColor::CYAN;
                    else if (b == 'j') color = BrickColor::WHITE;

                    Brick brick(x, y, color);
                    brick.setHitCount(1);
                    brick.setBonus(bonusesList[bonusIndex]);
                    bonusIndex++;
                    bricks.push_back(brick);
                } else {
                    // Brick standard (non bonus)
                    Brick brick(x, y, color);
                    brick.setHitCount(1);
                    bricks.push_back(brick);
                }

                // Ajout spécial SILVER et GOLD si besoin (ex. à col 2 et col 11 ligne 2)
                if (row == 2 && col == 2) {
                    Brick s(x, y, BrickColor::SILVER);
                    s.setHitCount(2);
                    bricks.back() = s;
                }
                else if (row == 2 && col == 11) {
                    Brick g(x, y, BrickColor::GOLD);
                    bricks.back() = g;
                }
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


BrickColor charToColor(char c) {
    switch (c) {
        case 'w': return BrickColor::WHITE;
        case 'o': return BrickColor::ORANGE;
        case 'c': return BrickColor::CYAN;
        case 'g': return BrickColor::GREEN;
        case 'r': return BrickColor::RED;
        case 'b': return BrickColor::BLUE;
        case 'm': return BrickColor::MAGENTA;
        case 'y': return BrickColor::YELLOW;
        case 's': return BrickColor::SILVER;
        case 'd': return BrickColor::GOLD;
        default:  return BrickColor::DEFAULT;
    }
}


// Check if all bricks have been destroyed (not alive)
bool Level::isCleared() const {
    for (const auto& brick : bricks) {
        if (brick.isAlive() && !brick.isIndestructible())
            return false;
    }
    return true;
}

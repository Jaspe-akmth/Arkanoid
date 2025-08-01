#include "Level.hpp"
#include <fstream>   // For ifstream
#include <string>    // For std::string
#include <iostream>  // For std::cerr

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

void Level::reset(int levelNumber) {
    bricks.clear();
    std::ifstream in("levels/level" + std::to_string(levelNumber) + ".txt");
    if (!in) {
        std::cerr << "Error loading level file levels/level" << levelNumber << ".txt\n";
        return;
    }

    for (int row = 0; row < BRICK_ROWS; ++row) {
        for (int col = 0; col < BRICK_COLS; ++col) {
            std::string token;
            in >> token;
            if (token == "." || token.empty()) continue;

            float x = col * BRICK_WIDTH;
            float y = row * BRICK_HEIGHT + 50;

            // Ex: token = "g:c" or "b" or "w:j"
            BrickColor color = charToColor(token[0]);
            Brick brick(x, y, color);
            if (color == BrickColor::SILVER)
                brick.setHitCount(2);  // Silver bricks take 2 hits
            else
                brick.setHitCount(1);  // All other bricks take 1 hit


            if (token.size() == 3 && token[1] == ':') {
                brick.setBonus(token[2]);  // ex: 'a', 'i', etc.
            }

            bricks.push_back(brick);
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


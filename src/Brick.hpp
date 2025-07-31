#ifndef BRICK_HPP
#define BRICK_HPP

#include <allegro5/allegro_primitives.h>  // For drawing rectangles
#include <allegro5/allegro_font.h>        // For rendering text (bonus characters)
#include <allegro5/allegro_ttf.h>         // For TrueType font support
#include <cctype>                         // For character utilities
#include "utils.hpp"                      // For game constants like BRICK_WIDTH, etc.

// Enum representing different brick colors and types
enum class BrickColor {
    DEFAULT,   // Normal brick
    WHITE,
    ORANGE,
    CYAN,
    GREEN,
    RED,
    BLUE,
    MAGENTA,
    YELLOW,
    SILVER,    // Requires multiple hits
    GOLD
};

class Brick {
public:
    // Constructor: initialize brick at (x, y) with optional color
    Brick(float x, float y, BrickColor color = BrickColor::DEFAULT);

    // Draw the brick (optionally draw bonus character with a font)
    void draw(ALLEGRO_FONT* bonusFont = nullptr) const;

    // State query
    bool isAlive() const;      // Is the brick still visible (not destroyed)?
    void destroy();            // Instantly destroy the brick

    // Getters for position and size
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;

    // Brick color and bonus
    BrickColor getColor() const;
    char getBonus() const;
    void setBonus(char b);     // Set bonus character

    // Handle being hit by the ball
    void hit();                // Reduces hit count or destroys brick
    bool isIndestructible() const;  // Whether brick is indestructible

    // Multi-hit brick support
    int getHitCount() const;
    void setHitCount(int count);

private:
    float x, y;                // Position on screen
    bool alive;                // Whether the brick is still active
    BrickColor color;          // Visual appearance and point value
    char bonus;                // Bonus granted when destroyed (or '\0' if none)
    int hitCount = 1;          // Number of hits required to destroy
};

#endif
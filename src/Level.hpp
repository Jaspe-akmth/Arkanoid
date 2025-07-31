#ifndef LEVEL_HPP
#define LEVEL_HPP

#include "Brick.hpp"                         // Include Brick class definition
#include "utils.hpp"                         // Include game constants
#include <allegro5/allegro_font.h>           // Include Allegro font handling
#include <cstdlib>                           // Include C standard library (e.g., for rand())
#include <vector>                            // Include vector container

class Level {
public:
    Level();                                 // Constructor

    // Draw all bricks in the level (may display bonuses with the given font)
    void draw(ALLEGRO_FONT* bonusFont) const;

    // Accessor to the bricks (allows modification)
    std::vector<Brick>& getBricks();

    // Check if all bricks are destroyed
    bool isCleared() const;

    // Reset the level with a new configuration (optionally specify level number for difficulty)
    void reset(int levelNumber = 1);

private:
    std::vector<Brick> bricks;               // Container for all bricks in the level
};

#endif
#ifndef LEVEL_HPP
#define LEVEL_HPP

#include "Brick.hpp"
#include "utils.hpp"
#include <allegro5/allegro_font.h>
#include <cstdlib>
#include <vector>

class Level {
public:
    Level();
    void draw(ALLEGRO_FONT* bonusFont) const;
    std::vector<Brick>& getBricks();
    bool isCleared() const;
    void reset(int levelNumber = 1);


private:
    std::vector<Brick> bricks;
};

#endif
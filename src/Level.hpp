#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <vector>
#include "Brick.hpp"
#include <allegro5/allegro_font.h>  // ajoute si nécessaire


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

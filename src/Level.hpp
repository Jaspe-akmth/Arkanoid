#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <vector>
#include "Brick.hpp"

class Level {
public:
    Level();
    void draw() const;
    std::vector<Brick>& getBricks();
    bool isCleared() const;

private:
    std::vector<Brick> bricks;
};

#endif

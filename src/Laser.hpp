#ifndef LASER_HPP
#define LASER_HPP

class Laser {
public:
    float x, y;
    float speed;
    bool active;

    Laser(float x, float y);
    void update();
    void draw() const;
};

#endif


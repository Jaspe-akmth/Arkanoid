#ifndef BALL_HPP
#define BALL_HPP

class Ball {
public:
    Ball();
    void update();
    void draw() const;
    void reset();
    void bounceHorizontal();
    void bounceVertical();
    float getX() const;
    float getY() const;
    float getDX() const;
    float getDY() const;
    void setDX(float dx);
    void setDY(float dy);
    void setX(float xVal);
    void setY(float yVal);



private:
    float x, y;
    float dx, dy;

};

#endif

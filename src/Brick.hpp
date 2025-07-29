#ifndef BRICK_HPP
#define BRICK_HPP

#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>  // assure-toi que cette ligne est bien présente en haut du fichier


// 🎨 Couleurs possibles des briques
enum class BrickColor {
    DEFAULT, WHITE, ORANGE, CYAN, GREEN, RED, BLUE, MAGENTA, YELLOW, SILVER, GOLD

};

class Brick {
public:
    Brick(float x, float y, BrickColor color = BrickColor::DEFAULT);
    void draw(ALLEGRO_FONT* bonusFont = nullptr) const;
    bool isAlive() const;
    void destroy();
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    BrickColor getColor() const;
    char getBonus() const;
    void setBonus(char b);
    void hit();
    bool isIndestructible() const;
    int getHitCount() const;
    void setHitCount(int count);





private:
    float x, y;
    bool alive;
    BrickColor color;
    char bonus;
    int hitCount = 1;


};

#endif


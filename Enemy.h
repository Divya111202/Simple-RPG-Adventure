#ifndef ENEMY_H
#define ENEMY_H

#include <string>

class Enemy {
private:
    std::string name;
    int health;
    int attack;

public:
    Enemy(std::string name, int health, int attack);
    std::string getName();
    int getHealth();
    int getAttack();
    void takeDamage(int dmg);
    bool isAlive();
};

#endif

#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <vector>

class Character {
private:
    std::string name;
    int health;
    int maxHealth;
    int attack;
    int defense;
    int level;
    int experience;
    int potionCount;

public:
    Character(std::string name);

    std::string getName();
    int getHealth();
    int getMaxHealth();
    int getAttack();
    int getDefense();
    int getLevel();
    int getExperience();
    int getPotionCount();

    void takeDamage(int dmg);
    void heal();
    void gainExperience(int xp);
    void levelUp();
    bool isAlive();
};

#endif

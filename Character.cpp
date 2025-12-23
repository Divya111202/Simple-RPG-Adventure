#include "Character.h"
#include <iostream>

Character::Character(std::string n) {
    name = n;
    level = 1;
    maxHealth = 100;
    health = maxHealth;
    attack = 20;
    defense = 10;
    experience = 0;
    potionCount = 3;
}

std::string Character::getName() { return name; }
int Character::getHealth() { return health; }
int Character::getMaxHealth() { return maxHealth; }
int Character::getAttack() { return attack; }
int Character::getDefense() { return defense; }
int Character::getLevel() { return level; }
int Character::getExperience() { return experience; }
int Character::getPotionCount() { return potionCount; }

void Character::takeDamage(int dmg) {
    int damageTaken = dmg - defense;
    if(damageTaken < 0) damageTaken = 0;
    health -= damageTaken;
    if(health < 0) health = 0;
}

void Character::heal() {
    if(potionCount > 0) {
        int healAmount = 30;
        health += healAmount;
        if(health > maxHealth) health = maxHealth;
        potionCount--;
        std::cout << "\033[1;32mYou used a potion and restored " << healAmount << " HP!\033[0m\n";
    } else {
        std::cout << "\033[1;31mNo potions left!\033[0m\n";
    }
}

void Character::gainExperience(int xp) {
    experience += xp;
    if(experience >= 50) {
        levelUp();
        experience = 0;
    }
}

void Character::levelUp() {
    level++;
    maxHealth += 20;
    health = maxHealth;
    attack += 5;
    defense += 3;
    potionCount++;
    std::cout << "\033[1;34mLevel Up! You are now level " << level << "!\033[0m\n";
    std::cout << "\033[1;33mPotion received! You now have " << potionCount << " potions.\033[0m\n";
}

bool Character::isAlive() {
    return health > 0;
}

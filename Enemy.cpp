#include "Enemy.h"

Enemy::Enemy(std::string n, int h, int a) {
    name = n;
    health = h;
    attack = a;
}

std::string Enemy::getName() { return name; }
int Enemy::getHealth() { return health; }
int Enemy::getAttack() { return attack; }

void Enemy::takeDamage(int dmg) {
    health -= dmg;
    if(health < 0) health = 0;
}

bool Enemy::isAlive() {
    return health > 0;
}

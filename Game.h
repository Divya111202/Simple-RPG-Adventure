#ifndef GAME_H
#define GAME_H

#include "Character.h"
#include "Enemy.h"

class Game {
private:
    Character* player;

public:
    void start();
    void battle(Enemy enemy);
    void displayStats();
};

#endif


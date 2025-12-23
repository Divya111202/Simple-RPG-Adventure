#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>

void Game::start() {
    std::cout << R"(
  _____   _____   _____   _____   _____
 |  __ \ / ____| |  __ \ / ____| |  __ \
 | |__) | |  __  | |__) | |  __  | | |  |
 |  _  /| | |_ | |  _  /| | |_ | | | |  |
 | | \ \| |__| | | | \ \| |__| | | | |  |
 |_|  \_\\_____| |_|  \_\\_____| |_| |_|
)" << std::endl;
    std::string name;
    std::cout << "\033[1;36mEnter your hero's name: \033[0m";
    std::getline(std::cin, name);

    player = new Character(name);
    std::cout << "\033[1;35mWelcome " << player->getName() << "! Your epic adventure begins...\033[0m\n";

    Enemy enemy1("Goblin", 50, 10);
    Enemy enemy2("Orc", 80, 15);
    Enemy enemy3("Dragon", 150, 25);

    battle(enemy1);
    if(player->isAlive()) battle(enemy2);
    if(player->isAlive()) battle(enemy3);

    if(player->isAlive()) {
        std::cout << "\033[1;32mCongratulations! You have defeated all enemies!\033[0m\n";
        std::cout << R"(
  __      _____ _   _ _ _ _
  \ \    / /_ _| \ | | | | |
   \ \  / / | ||  \| | | | |
    \ \/ /  | || |\  |_|_|_|
     \__/  |___|_| \_(_|_|_)
)" << std::endl;
    } else {
        std::cout << "\033[1;31mYou have fallen in battle. Game Over!\033[0m\n";
        std::cout << R"(
   _____                         ____
  / ____|                       / __ \
 | |  __  __ _ _ __ ___   ___   | |  | |_   _____ _ __
 | | |_ |/ _` | '_ ` _ \ / _ \  | |  | \ \ / / _ \ '__|
 | |__| | (_| | | | | | |  __/  | |__| |\ V /  __/ |
  \_____|\__,_|_| |_| |_|\___|   \____/  \_/ \___|_|
)" << std::endl;
    }

    delete player;
}

void Game::battle(Enemy enemy) {
    std::cout << "\n\033[1;33mA wild " << enemy.getName() << " appeared!\033[0m\n";
    if (enemy.getName() == "Goblin") {
        std::cout << R"(
   ,      ,
  /(      )\
 |  \____/  |
  \        /
   `------'
)" << std::endl;
    } else if (enemy.getName() == "Orc") {
        std::cout << R"(
   ____
  /    \
 |  O O  |
  \  ^  /
   ||||
   ||||
)" << std::endl;
    } else if (enemy.getName() == "Dragon") {
        std::cout << R"(
       .-~~~~-.
      /         \
     |  /\  /\  |
      \ \ \/ / /
       `------'
)" << std::endl;
    }

    while(player->isAlive() && enemy.isAlive()) {
        displayStats();
        std::cout << "\nChoose your action:\n";
        std::cout << "1. Attack\n2. Use Potion (" << player->getPotionCount() << " left)\n";
        std::cout << "Enter choice: ";
        std::string input;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        int choice;
        ss >> choice;

        if(choice == 1) {
            enemy.takeDamage(player->getAttack());
            std::cout << "\033[1;32mYou dealt " << player->getAttack() << " damage to " << enemy.getName() << "!\033[0m\n";
        } else if(choice == 2) {
            player->heal();
        } else {
            std::cout << "\033[1;31mInvalid choice!\033[0m\n";
        }

        if(enemy.isAlive()) {
            player->takeDamage(enemy.getAttack());
            std::cout << "\033[1;31m" << enemy.getName() << " attacked and dealt " << enemy.getAttack() << " damage!\033[0m\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }

    if(player->isAlive()) {
        std::cout << "\033[1;36mYou defeated " << enemy.getName() << "!\033[0m\n";
        player->gainExperience(50);
    }
}

void Game::displayStats() {
    std::cout << "\n\033[1;34m=== " << player->getName() << " Stats ===\033[0m\n";
    std::cout << "HP: " << player->getHealth() << "/" << player->getMaxHealth() 
              << " | Level: " << player->getLevel() 
              << " | Attack: " << player->getAttack() 
              << " | Defense: " << player->getDefense() << "\n";
    std::cout << R"(
   /|
  / |
 |  |
  \ |
   \|
)" << std::endl;
}

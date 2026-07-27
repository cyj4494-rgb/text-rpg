#ifndef WARRIOR_H
#define WARRIOR_H

#include "Player.h"
#include "monster.h"
#include <string>


class Warrior : public Player {

public:
	Warrior(std::string name, int hp, int mp, int power, int defence);
	void attack(Monster* monster, int& current_monster_HP, int& damaged_monster_HP);
};

#endif
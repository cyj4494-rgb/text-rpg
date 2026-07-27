#ifndef ARCHER_H
#define ARCHER_H

#include "Player.h"
#include <string>
#include "monster.h"

class Archer : public Player {

public:
	Archer(std::string name, int hp, int mp, int power, int defence);
	void attack(Monster* monster, int& current_monster_HP, int& damaged_monster_HP);
};

#endif
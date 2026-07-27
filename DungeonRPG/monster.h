#ifndef MONSTER_H
#define MONSTER_H

#include "player.h"
#include "item.h"

#include <string>

class Monster {
protected:
	std::string name;
	int hp, power, defence, dropItemPrice , expReward;
	std::string dropItemName;
public:
	Monster(std::string name, int hp, int power, int defence, std::string dropItemName, int dropItemPrice ,int expReward);
	virtual void attack(Player* player, int& current_player_HP , int& damaged_player_HP) = 0;
	std::string getdropItemName();
	int getpower();
	int getHP();
	int getexpReward();
	void setHP(int hp);
	int getDefence();
	std::string getName();
	Item getDroppedItem();
	virtual ~Monster();
};





#endif
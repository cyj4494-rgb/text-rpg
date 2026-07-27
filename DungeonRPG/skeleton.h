#ifndef SKELETON_H
#define SKELETON_H

#include "monster.h"
#include <string>

class skeleton : public Monster {

public:
	skeleton();
	void attack(Player* player, int& current_player_HP, int& damaged_player_HP);
};
#endif
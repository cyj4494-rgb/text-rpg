#ifndef SLIME_H
#define SLIME_H

#include "monster.h"
#include <string>

class slime : public Monster {

public:
	slime();
	void attack(Player* player, int& current_player_HP, int& damaged_player_HP);
};
#endif
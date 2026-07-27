#ifndef BEAR_H
#define BEAR_H

#include "monster.h"
#include <string>

class bear : public Monster {

public:
	bear();
	void attack(Player* player, int& current_player_HP, int& damaged_player_HP);
};
#endif
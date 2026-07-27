#pragma once
#ifndef DRAGON_H
#define DRAGON_H

#include "monster.h"
#include <string>

class dragon : public Monster {

public:
	dragon();
	void attack(Player* player, int& current_player_HP, int& damaged_player_HP);
};
#endif
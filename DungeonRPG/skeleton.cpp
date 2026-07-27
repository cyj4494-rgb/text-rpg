#include "skeleton.h"
#include <iostream>

skeleton::skeleton()
//hp power defence price exp
	: Monster("해골", 100, 100, 70, "뼈다구", 100, 100)
{
}

void skeleton::attack(Player* player, int& current_player_HP, int& damaged_player_HP) {
	std::cout << "* " << name << "의 공격" << std::endl;
	//실제 들어갈 데미지
	int fin_damaged = (power - player->getDefence()) > 0 ? power - player->getDefence() : 1;
	//맞은 후 플레이어 HP
	damaged_player_HP = current_player_HP - fin_damaged;
	std::cout << "플레이어에게 " << fin_damaged << " 데미지!" << std::endl;
	std::cout << "플레이어 HP: " << current_player_HP << " -> " << damaged_player_HP << std::endl;
	current_player_HP = damaged_player_HP;
}
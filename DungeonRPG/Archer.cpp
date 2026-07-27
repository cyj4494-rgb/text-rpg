#include "Archer.h"
#include <iostream>

Archer::Archer(std::string name, int hp, int mp, int power, int defence) : Player(name, hp, mp, power, defence) {
	this->job = "궁수";
	
	this->power += 30;
}
void Archer::attack(Monster* monster, int& current_monster_HP, int& damaged_monster_HP) {
	std::cout << "* 활을 쏜다" << std::endl;
	//최종데미지 계산 , 플레이어가 몬스터 공격 , 방어력 >= 공격력이면 데미지 1
	int fin_damage = ((power / 3) - monster->getDefence() > 0 ? (power / 3) - monster->getDefence() : 1);

	for (int i = 0; i < 3; i++) {
		std::cout << monster->getName() << "에게 " << fin_damage << " 데미지!" << std::endl;
		damaged_monster_HP = current_monster_HP - fin_damage;
		std::cout << monster->getName() << " HP: " << current_monster_HP << " -> " << damaged_monster_HP << std::endl;
		current_monster_HP = damaged_monster_HP;
		if (current_monster_HP <= 0) break;
	}
}
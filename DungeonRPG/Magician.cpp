#include "Magician.h"
#include <iostream>

Magician::Magician(std::string name, int hp, int mp, int power, int defence) : Player(name, hp, mp, power, defence) {
	this->job = "마법사";
	
	this->mp += 30;
}
void Magician::attack(Monster* monster, int& current_monster_HP, int& damaged_monster_HP) {
	std::cout << "* 마법을 쓴다" << std::endl;
	//최종데미지 계산 , 플레이어가 몬스터 공격 , 방어력 >= 공격력이면 데미지 1
	int fin_damage = (power - monster->getDefence() > 0 ? power - monster->getDefence() : 1);
	std::cout << monster->getName() << "에게 " << fin_damage << " 데미지!" << std::endl;
	damaged_monster_HP = current_monster_HP - fin_damage;
	std::cout << monster->getName() << " HP: " << current_monster_HP << " -> " << damaged_monster_HP << std::endl;
	current_monster_HP = damaged_monster_HP;
}
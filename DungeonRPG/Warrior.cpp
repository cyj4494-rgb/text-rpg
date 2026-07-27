#include "Warrior.h"
#include <iostream>

Warrior::Warrior(std::string name, int hp, int mp, int power, int defence) : Player(name, hp, mp, power, defence) {
	this->job = "전사";
	this->defence += 30;
}
void Warrior::attack(Monster* monster, int& current_monster_HP, int& damaged_monster_HP) {
	
	std::cout << "* 검을 휘두른다" << std::endl;
	//최종데미지 계산 , 플레이어가 몬스터 공격 , 방어력 >= 공격력이면 데미지 1
	int fin_damage = (power - monster->getDefence() > 0 ? power - monster->getDefence() : 1);
	std::cout << monster->getName() << "에게 " << fin_damage << " 데미지!" << std::endl;
	damaged_monster_HP = current_monster_HP - fin_damage;
	std::cout << monster->getName() << " HP: " << current_monster_HP << " -> " << damaged_monster_HP << std::endl;
	current_monster_HP = damaged_monster_HP;
}
#include "monster.h"
#include "item.h"
#include <iostream>

Monster::Monster(std::string name, int hp, int power, int defence, std::string dropItemName, int dropItemPrice , int expReward) {
	this->name = name;
	this->hp = hp;
	this->power = power;
	this->defence = defence;
	this->dropItemName = dropItemName;
	this->dropItemPrice = dropItemPrice;
	this->expReward = expReward;
}
int Monster::getpower() { return power; }
int Monster::getexpReward() { return expReward; }
std::string Monster::getdropItemName() { return dropItemName; }
int Monster::getHP() { return hp; }
void Monster::setHP(int hp) { this->hp = hp; }
int Monster::getDefence() { return defence; }
std::string Monster::getName() { return name; }
Item Monster::getDroppedItem() {
	Item dropItem = { dropItemName , dropItemPrice };
	return dropItem;
}
Monster::~Monster() {}
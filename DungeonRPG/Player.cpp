#include "player.h"
#include "monster.h"
#include <iostream>

	Player::Player(std::string name, int hp, int mp, int power, int defence) {
		this->name = name;
		this->hp = hp;
		this->mp = mp;
		this->power = power;
		this->defence = defence;
		this->exp = 0;
		this->level = 1;
		this->maxexp = 100;
	}
	void Player::addexp(int addexp) { 
		exp += addexp;
	}
	void Player::levelup() {
		level++;
		exp = 0;
		maxexp += 50;
		hp += 10;
		mp += 5;
		power += 5;
	}
	int Player::getlv() { return level; }
	int Player::getexp() { return exp; }
	int Player::getmaxexp() { return maxexp; }
	int Player::getHP() { return hp; }
	int Player::getMP() { return mp; }
	int Player::getPower() { return power; }
	int Player::getDefence() { return defence; }
	std::string Player::getJob() { return job; }
	void Player::setHP(int hp) { this->hp = hp; }
    
	void Player::printPlayerStatus() {
		std::cout << std::endl << "------------------------------------" << std::endl;
		std::cout << "닉네임: " << name << " | 직업: " << job << " | lv." << level << std::endl;
		std::cout << "HP: " << hp << " | MP: " << mp << " | 공격력 : " << power << " | 방어력: " << defence << std::endl;
		std::cout << std::endl << "------------------------------------" << std::endl;
	}
	Player::~Player() {}
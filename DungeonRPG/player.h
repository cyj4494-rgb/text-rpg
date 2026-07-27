#ifndef PLAYER_H
#define PLAYER_H

class Monster;
#include <string>

class Player {
protected:
	std::string name;
	std::string job;
	int level, hp, mp, power, defence , exp , maxexp;
public:
	Player(std::string name, int hp, int mp, int power, int defence);
	virtual void attack(Monster* monster , int& current_monster_HP, int& damaged_monster_HP) = 0;
	int getlv();
	void addexp(int addexp);
	void levelup();
	int addmaxexp();
	int getmaxexp();
	int getexp();
	int getHP();
	int getMP();
	int getPower();
	int getDefence();
	std::string getJob();
	void setHP(int hp);
	void printPlayerStatus() ;
	virtual ~Player();
};

#endif
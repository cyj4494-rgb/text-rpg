#include "Warrior.h"
#include "Magician.h"
#include "Archer.h"
#include "Thief.h"
#include "main.h"
#include "item.h"
#include "potionrecipe.h"
#include "slime.h"
#include "bear.h"

#include <iostream>
#include <vector>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <map>

using namespace std;



//템플릿 클래스 인벤토리
template<typename T>
class Inventory {
private:
	T* pItems_;
	int capacity_;
	int size_;
public:
    Inventory(const Inventory& other) {
		this->capacity_ = other.capacity_;
		this->size_ = other.size_;
		this->pItems_ = new T[other.capacity_];
		for (int i = 0; i < other.size_; i++) {
			this->pItems_[i] = other.pItems_[i];
		}
	}
	Inventory& operator=(const Inventory& other) {
		if (this == &other) {
			return *this;
		}
		delete[] this->pItems_;
		this->capacity_ = other.capacity_;
		this->size_ = other.size_;
		this->pItems_ = new T[other.capacity_];
		for (int i = 0; i < other.size_; i++) {
			this->pItems_[i] = other.pItems_[i];
		}
		return *this;
	}
	Inventory(int capacity) {
		this->capacity_ = capacity;
		this->size_ = 0;
		this->pItems_ = new T[capacity];
	}
	~Inventory() {
		delete[] this->pItems_;
	}
	int getItemCode(int i) {
		return pItems_[i - 1].ItemCode;
	}
	void Resize(int newCapacity) {
		T* newPItems_ = new T[newCapacity];
		for (int i = 0; i < size_; i++) {
			newPItems_[i] = pItems_[i];
		}
		delete[] pItems_;
		pItems_ = newPItems_;
		capacity_ = newCapacity;
	}
	void AddItem(T Item) {
		cout << "아이템 추가 시도 ... (현재 " << size_ << "/" << capacity_ << ")" << endl;
		if (size_ == capacity_) {
			cout << "인벤토리 자동 확장! (" << capacity_ << " -> " << capacity_ * 2 << ")" << endl;
			Resize(capacity_ * 2);
			pItems_[size_] = Item;
			size_++;
			cout << "아이템 추가 완료 (현재 " << size_ << "/" << capacity_ << ")" << endl;
			SortItems();
			return;
		}
		else {
			pItems_[size_] = Item;
			size_++;
			cout << "아이템 추가 완료 (현재 " << size_ << "/" << capacity_ << ")" << endl;
			SortItems();
		}

	}
	static bool compareByPrice(const Item& a, const Item& b) {
		return a.price < b.price;
	}
	void SortItems() {
		sort(pItems_, pItems_ + size_, compareByPrice);
	}
	void erase(int i){
		if (size_ == 1) size_--;
		else {
			for (int j = i; j < size_; j++) {
				pItems_[j - 1] = pItems_[j];
			}
			size_--;
		}
	}
	void PrintAllItems() const {
		cout << endl << "[ 인벤토리 (" << size_ << "/" << capacity_ << ") ]" << endl;
		for (int i = 0; i < size_; i++) {
			cout << i + 1 << ". " << pItems_[i].name << "(" << pItems_[i].price << "G)" << endl;
		}
	}
	const int GetSize() const { return size_; }
	const int GetCapacity() const { return capacity_; }
};

//선언
Inventory<Item> inventory(10);
vector<PotionRecipe> potionrecipe;

class PotionManager {
private:
	map<string, int> potionStock_;
	const int MAX_STOCK = 3;
public:
	void AddRecipe(const string& name) {
		potionStock_[name] = MAX_STOCK;
	}
	bool DispencePotion(const string& name) {
		if (potionStock_.find(name) == potionStock_.end()) {
			cout << "-> " << name << "지급 실패: 존재하지 않는 포션입니다" << endl;
			return false;
		}
		if (potionStock_[name] <= 0) {
			std::cout << "-> " << name << " 지급 실패: 재고 없음!" << endl;
			return false;
		}
		potionStock_[name]--;
		cout << "-> " << name << "지급 (재고: " << potionStock_[name] << ")" << endl;
		return true;
	}
	void ReturnPotion(const std::string& name) {
		if (potionStock_.find(name) == potionStock_.end()) {
			std::cout << "-> " << name << " 반환 실패: 존재하지 않는 포션입니다" << endl;
			return;
		}

		if (potionStock_[name] >= MAX_STOCK) {
			std::cout << "-> " << name << " 반환 실패: 이미 최대 재고입니다" << endl;
			return;
		}

		potionStock_[name]++;
		std::cout << "공병 반환  (재고: " << potionStock_[name] << ")" << endl;
	}
	int GetStock(const std::string& name) const {
		auto it = potionStock_.find(name);
		if (it != potionStock_.end()) {
			return it->second;
		}
		return 0;
	}
};

//게임 시작
void startRPG() {
	cout << "===========================================" << endl;
	cout << "   [ 던전 탈출 텍스트 RPG ]   " << endl;
	cout << "===========================================" << endl;
}
//스탯 입력
void setStatus(string& name , int stat[]) {
	cout << "용사의 이름을 입력해주세요: ";
	cin >> name;
	cout << endl << endl;
	while (1) {
		cout << "HP와 MP를 입력해주세요: ";
		cin >> stat[0] >> stat[1];
		if(stat[0])
		if (stat[0] < 50 || stat[1] < 50) {
			cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
		}
		else break;
	}
	
	while (1) {
		cout << "공격력과 방어력을 입력해주세요: ";
		cin >> stat[2] >> stat[3];
		if (stat[2] < 50 || stat[3] < 50) {
			cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요." << endl;
		}
		else break;
	}
	cout << endl;
}
//스탯 출력
void printStatus(string name, int stat[]) {
	cout << "====================================" << endl;
	cout << "  " << name << "의 현재 능력치" << endl;
	cout << "====================================" << endl;
	cout << "HP : " << stat[0] << "    MP : " << stat[1] << endl;
	cout << "공격력 : " << stat[2] << "    방어력 : " << stat[3] << endl;
	cout << "====================================" << endl << endl;

}
//스탯 강화
void UpdateStatus(bool& isGameStartInV, string name , int stat[], int& HP_PotionInV, int& MP_PotionInV) {
	cout << "* HP 강화 포션 5개 , MP 강화 포션 5개가 기본 지급되었습니다." << endl;
	cout << "============================================" << endl;
	cout << "<캐릭터 강화>" << endl;
	cout << "1. HP UP    2. MP UP    3. 공격력 2배" << endl;
	cout << "4. 방어력 2배   5. 현재 능력치   0. 게임 시작" << endl;
	cout << "============================================" << endl;
	int choice;
	while (!isGameStartInV) {
		cout << "번호를 선택해주세요: ";
		cin >> choice;
		switch (choice) {
		case 1:
			if (HP_PotionInV == 0) {
				cout << "포션 부족" << endl;
				break;
			}
			stat[0] += 20;
			HP_PotionInV--;
			cout << "HP가 20 증가했습니다 . (HP 강화 포션 차감 남은 포션 " << HP_PotionInV << "개)" << endl;
			break;

		case 2:
			if (MP_PotionInV == 0) {
				cout << "포션 부족" << endl;
				break;
			}
			stat[1] += 20;
			MP_PotionInV--;
			cout << "MP가 20 증가했습니다 . (MP 강화 포션 차감 남은 포션 " << MP_PotionInV << "개)" << endl;
			break;

		case 3:
			stat[2] *= 2;
			cout << "공격력이 2배가 되었습니다" << endl;
			break;

		case 4:
			stat[3] *= 2;
			cout << "방어력이 2배가 되었습니다" << endl;
			break;
		case 5:
			printStatus(name, stat);
			break;

		case 0:
			cout << "게임을 시작합니다!" << endl;
			isGameStartInV = true;
			break;
		}
	}
}
//직업 선택
void selectJob(string name, Player*& player, int stat[]) {
	int jobNumber;
	cout << endl << "<전직 시스템>" << endl;
	cout << name << "님, 직업을 선택해주세요!" << endl;
	cout << "1. 전사  2. 마법사  3.도적  4.궁수" << endl;
	cout << "선택: ";
	cin >> jobNumber;
	switch (jobNumber) {
	case 1:
		cout << "* 전사로 전직하였습니다. (defence +30)" << endl;
		player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case 2:
		cout << "* 마법사로 전직하였습니다. (mp +30)" << endl;
		player = new Magician(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case 3:
		cout << "* 도적으로 전직하였습니다. (hp +30)" << endl;
		player = new Thief(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case 4:
		cout << "* 궁수로 전직하였습니다. (power +30)" << endl;
		player = new Archer(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	}

}
//배틀 시작 함수
void Battle(string name, Player* player, Monster* monster , int stat[]) {
	int current_monster_HP = monster->getHP();
	int damaged_monster_HP;
	int current_player_HP = player->getHP();
	int damaged_player_HP;
	int current_player_MP = player->getMP();

	cout << endl  << "[ 전투 시작! ] " << name << "(" << player->getJob() << ") vs " << monster->getName() << endl << endl;
	while (1) {
		//플레이어 턴
		int select = 0;
		cout << endl << "--- 플레이어 턴 ---" << endl;
		cout << "1. 공격" << endl;
		cout << "2. 아이템 사용" << endl;
		cout << "선택: ";
		cin >> select; cout << endl;
		
		switch (select) {
			//공격 case
		case 1:
			player->attack(monster, current_monster_HP, damaged_monster_HP);
			// 몬스터가 죽었는지 확인 
			if (current_monster_HP <= 0) {
				std::cout << " (사망)" << std::endl;
			}
			break;
			// 아이템 사용 case
		case 2:
			int inventoryselectnum;
			while (1) {
				
				inventory.PrintAllItems();
				cout << "0. 인벤토리 나가기" << endl;
				cout << "사용할 아이템 번호 : ";
				cin >> inventoryselectnum; cout << endl;
				//번호 무결성 검사
				if (inventoryselectnum > inventory.GetSize()) {
					cout << "존재하지 않는 아이템 번호입니다." << endl;
				}
				//사용할 아이템의 번호의 아이템 코드값에 따라서 어떤 아이템이 실행될 지 결정
				//0을 눌러 나가면 바로 쳐맞는데 안쳐맞도록 고치고싶지만 나중에 하는 것으로..
				else if (inventoryselectnum == 0) break;
				else if (inventory.getItemCode(inventoryselectnum) == 101) {
					cout << "HP 포션 사용! HP 50 회복 (" << current_player_HP << " -> " << ((current_player_HP + 50 > player->getHP()) ? player->getHP() : current_player_HP + 50) << ")";
					current_player_HP = (current_player_HP + 50 > player->getHP()) ? player->getHP() : current_player_HP + 50;
					inventory.erase(inventoryselectnum);
					break;
				}
				else if (inventory.getItemCode(inventoryselectnum) == 102) {
					cout << "MP 포션 사용! MP 50 회복 (" << current_player_MP << " -> " << ((current_player_MP + 50 > player->getMP()) ? player->getMP() : current_player_MP + 50) << ")";
					current_player_MP = (current_player_MP + 50 > player->getMP()) ? player->getMP() : current_player_MP + 50;
					inventory.erase(inventoryselectnum);
					break;
				}
				
				//번호는 맞지만 사용할 수 없는 아이템
				else cout << "사용할 수 없는 아이템입니다." << endl;
			}
			break;
		}
		//몬스터가 죽었으면 while문 나가기
		if (current_monster_HP <= 0) {
			break;
		}

		//몬스터 턴
		cout << endl << "--- 몬스터 턴 ---" << endl;
		monster->attack(player , current_player_HP , damaged_player_HP);
		//플레이어가 죽었는지 확인
		if (current_player_HP <= 0) {
			cout << "(사망)" << endl;
			break;
		}
	}
	//전투 종료 
	if (current_monster_HP <= 0) {
		cout << endl << "★ 전투 승리!!" << endl;
		//경험치 획득 및 레벨 업
		cout << "경험치 +" << monster->getexpReward() << " 획득!";
		player->addexp(monster->getexpReward());
		cout << " (현재 경험치 : " << player->getexp() << "/" << player->getmaxexp() << ")" << endl;
		if (player->getexp() >= player->getmaxexp()) {
			player->levelup();
			cout << endl << "... 레벨업 조건 충족" << endl << "  -> 레벨 업! lv." << player->getlv() - 1 << " -> lv." << player->getlv() << endl;
			cout << "  -> HP +10, MP +5, 공격력 +5 증가!" << endl;
			
		}
		
		//아이템 드롭
		cout << " -> " << monster->getdropItemName() << " 획득!" << endl;
		cout << " -> 인벤토리에 저장되었습니다." << endl;
		inventory.AddItem(monster->getDroppedItem());
	}
	else if(current_player_HP <= 0){
		cout << "전투 패배.." << endl;
	}
}
//메인 메뉴
void mainMenu(string name, Player* player , int stat[]) {
	int select = 10;
	while (true) {
		cout << endl << "=== 메인 메뉴 ===" << endl;
		cout << "1. 던전 입장" << endl;
		cout << "2. 인벤토리 확인" << endl;
		cout << "3. 포션 제작소" << endl;
		cout << "4. 스탯 확인" << endl;
		cout << "0. 게임 종료" << endl;
		cout << endl << "선택: ";

		if (!(cin >> select)) {
			cout << "숫자만 입력해주세요." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		switch (select) {
		case 1: {
			// 몬스터를 할당하고 그 몬스터와 배틀
			Monster* monster1 = nullptr;
			Monster* monster2 = nullptr;
			monster2 = new slime();
			monster1 = new bear();
			
			Battle(name, player, monster1, stat);
			Battle(name, player, monster2, stat);
			
			delete monster1;
			delete monster2;
			break;
		}
		case 2:
			//인벤토리 물품 확인
			inventory.PrintAllItems();
			break;
		case 3:
			PotionShop();
			break;

		case 4:
			player->printPlayerStatus();
			break;
		case 0:
			cout << "게임을 종료합니다" << endl;
			return;
		}
	}


}
//시작 시 스탯 강화 포션
void setPotion(int count, int* p_HPUPPotion, int* p_MPUPPotion) {
	*p_HPUPPotion = count;
	*p_MPUPPotion = count;
}
//포션 샵
void ShowAllRecipes() {
	for (int i = 0; i < potionrecipe.size(); i++) {
		cout << potionrecipe[i].name << " : " << potionrecipe[i].grd1 << " x1 " << potionrecipe[i].grd2 << " x1" << endl;
	}
}
void SearchByName(string name) {
	cout << endl;
	for (int i = 0; i < potionrecipe.size(); i++) {
		if (potionrecipe[i].name == name) {
			cout << "-> " << potionrecipe[i].name << " : " << potionrecipe[i].grd1 << " x1 " << potionrecipe[i].grd2 << " x1" << endl;
			break;
		}
		if (i == potionrecipe.size() - 1) { cout << "찾을 수 없습니다" << endl; }
	}  
}
void SearchByIngredient(string ingredient) {
	cout << endl;
	int cnt = 0;
	for (int i = 0; i < potionrecipe.size(); i++) {
		if (potionrecipe[i].grd1 == ingredient || potionrecipe[i].grd2 == ingredient) {
			cnt++;
			cout << "-> " << potionrecipe[i].name << " : " << potionrecipe[i].grd1 << " x1 " << potionrecipe[i].grd2 << " x1" << endl;
		}
	}
	cout << "총 " << cnt << "개의 레시피를 찾았습니다." << endl;
}
void PotionShop() {
	int select = 10;
	

	while (true) {
		cout << endl << "=== 포션 제작소 ===" << endl;
		cout << "1. 전체 레시피 보기" << endl;
		cout << "2. 포션 이름으로 검색" << endl;
		cout << "3. 재료로 검색" << endl;
		cout << "0. 돌아가기" << endl << endl;

		cout << "선택: ";

		if (!(cin >> select)) {
			cout << "숫자만 입력해주세요." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		switch (select) {
		case 1:
			ShowAllRecipes();
			break;

		case 2: {
			string potionName;
			cout << "검색할 포션 이름 : ";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, potionName); cout << endl;
			SearchByName(potionName);
			break;
		}
		case 3: {
			string grdName;
			cout << "검색할 재료: ";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, grdName);
			SearchByIngredient(grdName);
			break;
		}
		case 0:
			cout << "포션 제작소를 나갑니다." << endl;
			return;

		}
	}
	
}  
//메인
int main() {
	//STEP 7 포션 제작소
	PotionRecipe recipe1 = { "HP포션" , "허브" , "맑은물" };
	PotionRecipe recipe2 = { "MP포션" , "허브", "베리" };
	potionrecipe.push_back(recipe1);
	potionrecipe.push_back(recipe2);
	//STEP 1 변수 세팅
	// [0] : HP / [1] : MP / [2] / ATK / [3] : DEF //
	// 스탯배열
	const int SIZE = 4;
	int stat[SIZE] = { 0 };
	//HP 강화 , MP 강화 포션 갯수
	int HPUPPotion;
	int MPUPPotion;
	setPotion(5, &HPUPPotion, &MPUPPotion);

	// 게임 종료 플래그
	bool isGameStart = false;
	// 이름 변수
	string name;

	//STEP3 스탯관리
	startRPG();
	setStatus(name, stat);
	printStatus(name, stat);
	UpdateStatus(isGameStart ,name, stat , HPUPPotion, MPUPPotion);
	//STEP4 플레이어 클래스 생성
	Player* player = nullptr;
	selectJob(name, player, stat);
	player->printPlayerStatus();
	//도전과제 STEP4 전투중 인벤토리 ( 포션 셋팅)
	Item HPPotion = { "HP포션" , 50 , 101 };
	Item MPPotion = { "MP포션" , 50 , 102 };
	inventory.AddItem(HPPotion);
	inventory.AddItem(MPPotion);
	
	//STEP6 인벤토리 + 아이템 드롭 + 메인메뉴
	mainMenu(name , player , stat);
	delete player;


	
	
} 
#include "main.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include "Archer.h"
#include "Magician.h"
#include "Thief.h"
#include "Warrior.h"
#include "bear.h"
#include "dragon.h"
#include "item.h"
#include "potionrecipe.h"
#include "skeleton.h"
#include "slime.h"

//브렌치 테스트

using namespace std;

// 템플릿 클래스 인벤토리
template <typename T>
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
	~Inventory() { delete[] this->pItems_; }
	int getItemCode(int i) { return pItems_[i - 1].ItemCode; }
	string getItemName(int i) { return pItems_[i - 1].name; }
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
		cout << "아이템 추가 시도 ... (현재 " << size_ << "/" << capacity_ << ")"
			<< endl;
		if (size_ == capacity_) {
			cout << "인벤토리 자동 확장! (" << capacity_ << " -> " << capacity_ * 2
				<< ")" << endl;
			Resize(capacity_ * 2);
			pItems_[size_] = Item;
			size_++;
			cout << "아이템 추가 완료 (현재 " << size_ << "/" << capacity_ << ")"
				<< endl;
			SortItems();
			return;
		}
		else {
			pItems_[size_] = Item;
			size_++;
			cout << "아이템 추가 완료 (현재 " << size_ << "/" << capacity_ << ")"
				<< endl;
			SortItems();
		}
	}
	static bool compareByPrice(const Item& a, const Item& b) {
		return a.price < b.price;
	}
	void SortItems() { sort(pItems_, pItems_ + size_, compareByPrice); }
	void erase(int i) {
		if (size_ == 1)
			size_--;
		else {
			for (int j = i; j < size_; j++) {
				pItems_[j - 1] = pItems_[j];
			}
			size_--;
		}
	}
	// [추가] 이름으로 인벤토리 내 아이템 인덱스(1부터 시작) 찾기 (없으면 -1)
	int FindItemByName(const string& name) const {
		for (int i = 0; i < size_; i++) {
			if (pItems_[i].name == name) {
				return i + 1;  // 1-based index
			}
		}
		return -1;
	}
	void PrintAllItems() const {
		cout << endl
			<< "[ 인벤토리 (" << size_ << "/" << capacity_ << ") ]" << endl;
		for (int i = 0; i < size_; i++) {
			cout << i + 1 << ". " << pItems_[i].name << "(" << pItems_[i].price
				<< "G)" << endl;
		}
	}
	const int GetSize() const { return size_; }
	const int GetCapacity() const { return capacity_; }
};

// 포션 재고 관리 클래스
class PotionManager {
private:
	map<string, int> potionStock_;
	const int MAX_STOCK = 3;

public:
	void AddRecipe(const string& name) { potionStock_[name] = MAX_STOCK; }

	bool DispensePotion(const string& name) {
		if (potionStock_.find(name) == potionStock_.end()) {
			cout << "-> " << name << " 지급 실패: 존재하지 않는 포션입니다!" << endl;
			return false;
		}
		if (potionStock_[name] <= 0) {
			cout << "-> " << name << " 지급 실패: 재고 없음!" << endl;
			return false;
		}

		potionStock_[name]--;
		cout << "-> " << name << " 지급  (남은 재고: " << potionStock_[name] << ")"
			<< endl;
		return true;
	}

	bool ReturnPotion(const string& name) {
		if (potionStock_.find(name) == potionStock_.end()) {
			cout << "-> " << name << " 반환 실패: 존재하지 않는 포션입니다!" << endl;
			return false;
		}

		if (potionStock_[name] >= MAX_STOCK) {
			cout << "-> " << name << " 반환 실패: 이미 최대 재고(" << MAX_STOCK
				<< "개)입니다!" << endl;
			return false;
		}

		potionStock_[name]++;
		cout << "-> " << name << " 공병 반환 (현재 재고: " << potionStock_[name]
			<< ")" << endl;
		return true;
	}

	int GetStock(const string& name) const {
		auto it = potionStock_.find(name);
		if (it != potionStock_.end()) {
			return it->second;
		}
		return 0;
	}

	void PrintAllStock() const {
		cout << endl << "=== [ 현재 포션 재고 ] ===" << endl;
		if (potionStock_.empty()) {
			cout << "등록된 포션이 없습니다." << endl;
			return;
		}
		for (const auto& pair : potionStock_) {
			cout << "- " << pair.first << " : " << pair.second << " / " << MAX_STOCK
				<< "개" << endl;
		}
	}
};

// 전역 객체 선언
Inventory<Item> inventory(10);
vector<PotionRecipe> potionrecipe;
PotionManager potionManager;
map<int, Monster*> stage;

const Item HPPotionItem = { "HP포션", 50, 101 };
const Item MPPotionItem = { "MP포션", 50, 102 };

// 함수 선언
void PotionShop();

// 게임 시작
void startRPG() {
	cout << "===========================================" << endl;
	cout << "    [ 던전 탈출 텍스트 RPG ]    " << endl;
	cout << "===========================================" << endl;
}

// 스탯 입력
void setStatus(string& name, int stat[]) {
	cout << "용사의 이름을 입력해주세요: ";
	cin >> name;
	cout << endl << endl;
	while (1) {
		cout << "HP와 MP를 입력해주세요: ";
		cin >> stat[0] >> stat[1];
		if (stat[0] < 50 || stat[1] < 50) {
			cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
		}
		else
			break;
	}

	while (1) {
		cout << "공격력과 방어력을 입력해주세요: ";
		cin >> stat[2] >> stat[3];
		if (stat[2] < 50 || stat[3] < 50) {
			cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요." << endl;
		}
		else
			break;
	}
	cout << endl;
}

// 스탯 출력
void printStatus(string name, int stat[]) {
	cout << "====================================" << endl;
	cout << "  " << name << "의 현재 능력치" << endl;
	cout << "====================================" << endl;
	cout << "HP : " << stat[0] << "    MP : " << stat[1] << endl;
	cout << "공격력 : " << stat[2] << "    방어력 : " << stat[3] << endl;
	cout << "====================================" << endl << endl;
}

// 스탯 강화
void UpdateStatus(bool& isGameStartInV, string name, int stat[],
	int& HP_PotionInV, int& MP_PotionInV) {
	cout << "* HP 강화 포션 5개 , MP 강화 포션 5개가 기본 지급되었습니다."
		<< endl;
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
			cout << "HP가 20 증가했습니다 . (HP 강화 포션 차감 남은 포션 "
				<< HP_PotionInV << "개)" << endl;
			break;

		case 2:
			if (MP_PotionInV == 0) {
				cout << "포션 부족" << endl;
				break;
			}
			stat[1] += 20;
			MP_PotionInV--;
			cout << "MP가 20 증가했습니다 . (MP 강화 포션 차감 남은 포션 "
				<< MP_PotionInV << "개)" << endl;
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

// 직업 선택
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

// 배틀 시작 함수
// 배틀 시작 함수 (승리 시 true, 패배/사망 시 false 반환)
bool Battle(string name, Player* player, Monster* monster, int stat[]) {
	int current_monster_HP = monster->getHP();
	int damaged_monster_HP = 0;
	int current_player_HP = player->getHP();
	int damaged_player_HP = 0;
	int current_player_MP = player->getMP();

	cout << endl << "===========================================" << endl;
	cout << "[ 전투 시작! ] " << name << "(" << player->getJob() << ") vs "
		<< monster->getName() << endl;
	cout << "===========================================" << endl;

	while (true) {
		int select = 0;
		cout << endl
			<< "--- 플레이어 턴 (현재 HP: " << current_player_HP << ") ---"
			<< endl;
		cout << "1. 공격" << endl;
		cout << "2. 아이템 사용" << endl;
		cout << "선택: ";
		cin >> select;
		cout << endl;

		switch (select) {
		case 1:
			player->attack(monster, current_monster_HP, damaged_monster_HP);
			if (current_monster_HP <= 0) {
				cout << " -> " << monster->getName() << " (처치됨!)" << endl;
			}
			break;

		case 2:
			int inventoryselectnum;
			while (true) {
				inventory.PrintAllItems();
				cout << "0. 인벤토리 나가기" << endl;
				cout << "사용할 아이템 번호 : ";
				cin >> inventoryselectnum;
				cout << endl;

				if (inventoryselectnum == 0) break;

				if (inventoryselectnum > inventory.GetSize() ||
					inventoryselectnum <= 0) {
					cout << "존재하지 않는 아이템 번호입니다." << endl;
					continue;
				}

				int itemCode = inventory.getItemCode(inventoryselectnum);

				if (itemCode == 101) {  // HP 포션
					int maxHP = player->getHP();
					int recoveredHP = (current_player_HP + 50 > maxHP)
						? maxHP
						: current_player_HP + 50;
					cout << "HP 포션 사용! HP 50 회복 (" << current_player_HP << " -> "
						<< recoveredHP << ")" << endl;
					current_player_HP = recoveredHP;
					inventory.erase(inventoryselectnum);
					break;
				}
				else if (itemCode == 102) {  // MP 포션
					int maxMP = player->getMP();
					int recoveredMP = (current_player_MP + 50 > maxMP)
						? maxMP
						: current_player_MP + 50;
					cout << "MP 포션 사용! MP 50 회복 (" << current_player_MP << " -> "
						<< recoveredMP << ")" << endl;
					current_player_MP = recoveredMP;
					inventory.erase(inventoryselectnum);
					break;
				}
				else {
					cout << "사용할 수 없는 아이템입니다." << endl;
				}
			}
			break;
		}

		// 몬스터 처치 시 승리 처리 후 루프 종료
		if (current_monster_HP <= 0) break;

		// 몬스터 턴
		cout << endl << "--- 몬스터 턴 ---" << endl;
		monster->attack(player, current_player_HP, damaged_player_HP);

		// 플레이어 사망 체크
		if (current_player_HP <= 0) {
			cout << name << "이(가) 쓰러졌습니다... (사망)" << endl;
			break;
		}
	}

	// 전투 결과 처리
	if (current_monster_HP <= 0) {
		cout << endl << "★ 전투 승리!!" << endl;
		cout << "경험치 +" << monster->getexpReward() << " 획득!";
		player->addexp(monster->getexpReward());
		cout << " (현재 경험치 : " << player->getexp() << "/" << player->getmaxexp()
			<< ")" << endl;

		if (player->getexp() >= player->getmaxexp()) {
			player->levelup();
			cout << endl << "... 레벨업 조건 충족!" << endl;
			cout << "  -> 레벨 업! lv." << player->getlv() - 1 << " -> lv."
				<< player->getlv() << endl;
			cout << "  -> HP +10, MP +5, 공격력 +5 증가!" << endl;
		}

		cout << " -> " << monster->getdropItemName() << " 획득!" << endl;
		cout << " -> 인벤토리에 저장되었습니다." << endl;
		inventory.AddItem(monster->getDroppedItem());
		return true;  // 승리 리턴
	}
	else {
		cout << endl << "전투 패배..." << endl;
		return false;  // 패배 리턴
	}
}

// 메인 메뉴
void mainMenu(string name, Player* player, int stat[]) {
	int select = 10;
	while (true) {
		cout << endl << "=== 메인 메뉴 ===" << endl;
		cout << "1. 던전 입장" << endl;
		cout << "2. 인벤토리 확인" << endl;
		cout << "3. 포션 제작소 (재고 관리)" << endl;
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
			Monster* monster1 = new slime();
			Monster* monster2 = new bear();
			Monster* monster3 = new skeleton();
			Monster* monster4 = new dragon();
			stage[1] = monster1;
			stage[2] = monster2;
			stage[3] = monster3;
			stage[4] = monster4;

			bool isStageCleared = true;

			for (const auto& it : stage) {
				bool isVictory = Battle(name, player, it.second, stat);
				if (!isVictory) break;
				if (it.first == 4) {
					cout << "게임 클리어!" << endl;
					return;
				}
			}

			delete monster1;
			delete monster2;
			delete monster3;
			delete monster4;
			break;
		}
		case 2:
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

// 시작 시 스탯 강화 포션
void setPotion(int count, int* p_HPUPPotion, int* p_MPUPPotion) {
	*p_HPUPPotion = count;
	*p_MPUPPotion = count;
}

// 포션 샵 기능들
void ShowAllRecipes() {
	cout << endl << "=== [ 포션 레시피 목록 ] ===" << endl;
	for (size_t i = 0; i < potionrecipe.size(); i++) {
		cout << "- " << potionrecipe[i].name << " : " << potionrecipe[i].grd1
			<< " x1, " << potionrecipe[i].grd2 << " x1"
			<< " (현재 재고: " << potionManager.GetStock(potionrecipe[i].name)
			<< "개)" << endl;
	}
}

void SearchByName(string name) {
	cout << endl;
	bool found = false;
	for (size_t i = 0; i < potionrecipe.size(); i++) {
		if (potionrecipe[i].name == name) {
			cout << "-> " << potionrecipe[i].name << " : " << potionrecipe[i].grd1
				<< " x1, " << potionrecipe[i].grd2 << " x1"
				<< " (재고: " << potionManager.GetStock(name) << "개)" << endl;
			found = true;
			break;
		}
	}
	if (!found) cout << "찾을 수 없습니다." << endl;
}

void SearchByIngredient(string ingredient) {
	cout << endl;
	int cnt = 0;
	for (size_t i = 0; i < potionrecipe.size(); i++) {
		if (potionrecipe[i].grd1 == ingredient ||
			potionrecipe[i].grd2 == ingredient) {
			cnt++;
			cout << "-> " << potionrecipe[i].name << " : " << potionrecipe[i].grd1
				<< " x1, " << potionrecipe[i].grd2 << " x1" << endl;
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
		cout << "4. 포션 지급" << endl;
		cout << "5. 공병 반환" << endl;
		cout << "6. 전체 재고 확인" << endl;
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
			getline(cin, potionName);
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
		case 4: {  // 1, 2 번으로 선택하여 지급 받아 인벤토리에 추가
			int choice = 0;
			cout << endl << "[ 포션 지급 ]" << endl;
			cout << "1. HP포션  2. MP포션" << endl;
			cout << "지급받을 포션 선택: ";
			cin >> choice;

			if (choice == 1) {
				if (potionManager.DispensePotion("HP포션")) {
					inventory.AddItem(HPPotionItem);
				}
			}
			else if (choice == 2) {
				if (potionManager.DispensePotion("MP포션")) {
					inventory.AddItem(MPPotionItem);
				}
			}
			else {
				cout << "잘못된 번호입니다." << endl;
			}
			break;
		}
		case 5: {  // 1, 2 번으로 선택하여 인벤토리에 있을 때만 반환
			int choice = 0;
			cout << endl << "[ 공병 반환 ]" << endl;
			cout << "1. HP포션  2. MP포션" << endl;
			cout << "반환할 포션 선택: ";
			cin >> choice;

			string targetName = "";
			if (choice == 1)
				targetName = "HP포션";
			else if (choice == 2)
				targetName = "MP포션";
			else {
				cout << "잘못된 번호입니다." << endl;
				break;
			}

			// 인벤토리에 소지하고 있는지 확인
			int itemIdx = inventory.FindItemByName(targetName);
			if (itemIdx == -1) {
				cout << "-> 인벤토리에 " << targetName
					<< "이(가) 없어 반환할 수 없습니다!" << endl;
			}
			else {
				// 재고 추가 성공 시 인벤토리에서 아이템 제거
				if (potionManager.ReturnPotion(targetName)) {
					inventory.erase(itemIdx);
					cout << "-> 인벤토리에서 " << targetName
						<< " 1개를 반환 처리했습니다." << endl;
				}
			}
			break;
		}
		case 6:
			potionManager.PrintAllStock();
			break;

		case 0:
			cout << "포션 제작소를 나갑니다." << endl;
			return;
		}
	}
}

// 메인
int main() {
	// STEP 7 포션 제작소 레시피 및 재고 등록
	PotionRecipe recipe1 = { "HP포션", "허브", "맑은물" };
	PotionRecipe recipe2 = { "MP포션", "허브", "베리" };

	potionrecipe.push_back(recipe1);
	potionrecipe.push_back(recipe2);

	// 레시피 등록과 동시에 포션 재고 초기화(각 3개씩)
	potionManager.AddRecipe("HP포션");
	potionManager.AddRecipe("MP포션");

	// STEP 1 변수 세팅
	const int SIZE = 4;
	int stat[SIZE] = { 0 };

	int HPUPPotion;
	int MPUPPotion;
	setPotion(5, &HPUPPotion, &MPUPPotion);

	bool isGameStart = false;
	string name;

	// STEP 3 스탯 관리
	startRPG();
	setStatus(name, stat);
	printStatus(name, stat);
	UpdateStatus(isGameStart, name, stat, HPUPPotion, MPUPPotion);

	// STEP 4 플레이어 클래스 생성
	Player* player = nullptr;
	selectJob(name, player, stat);
	player->printPlayerStatus();

	// 전투용 기본 포션 인벤토리 추가
	inventory.AddItem(HPPotionItem);
	inventory.AddItem(MPPotionItem);

	// STEP 6 메인 메뉴 실행
	mainMenu(name, player, stat);

	delete player;
	return 0;
}
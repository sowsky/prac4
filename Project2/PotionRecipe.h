#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

class StockManager {
public:
	StockManager() {};

	void InitializeStock(string name) {
		stock[name] = maxCount;
	}
	bool DispensePotion(string name) {
		if (stock[name] > 0) {
			--stock[name];
			return true;
		}
		else {
			return false;
		}
	}
	void ReturnPotion(string name) {
		if (stock.find(name) != stock.end()) {
			cout << name << "공병" << maxCount - GetStock(name) << "개 환수" << endl;
			InitializeStock(name);
		}
		else {
			cout << name << "은 없는 포션입니다" << endl;
		}
	}
	int GetStock(string name) {
		if (stock.find(name) != stock.end()) {
			return stock[name];
		}
		else {
			cout << name << "은 없는 포션 입니다" << endl;
			return -1;
		}
	}
private:
	const int maxCount = 3;
	map<string, int> stock;
};

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
	string potionName;
	vector<string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

	// 생성자: 재료 목록을 받아 초기화하도록 수정
	PotionRecipe(const  string& name, const  vector< string>& ingredients)
		: potionName(name), ingredients(ingredients) {
	}
};

class RecipeManager {
public:
	void AddRecipe(string name, vector<string> ingredients) {
		recipes.push_back(PotionRecipe(name, ingredients));
	}
	const vector<PotionRecipe>& GetAllRecipes()const { return recipes; }

	vector<PotionRecipe> findRecipesByIngredient(string ingredient) {
		vector<PotionRecipe> tempRec;
		for (int i = 0; i < recipes.size(); i++) {
			vector<string> temp = recipes[i].ingredients;
			if (find(temp.begin(), temp.end(), ingredient) != temp.end()) {
				tempRec.push_back(FindRecipeByName(recipes[i].potionName));
			}
		}
		return tempRec;
	}

	PotionRecipe FindRecipeByName(string name) {
		for (int i = 0; i < recipes.size(); i++) {
			if (recipes[i].potionName == name)
				return recipes[i];	
		}

	}

private:
	vector<PotionRecipe> recipes;
};


// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
	//vector<PotionRecipe> recipes;
	StockManager stockManager;
	RecipeManager recipes;

public:
	// addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
	void addRecipe(const string& name, const  vector<string>& ingredients) {
		recipes.AddRecipe(name, ingredients);
		stockManager.InitializeStock(name);
		cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << endl;
	}

	// 모든 레시피 출력 메서드
	void displayAllRecipes() const {
		const vector<PotionRecipe>& allRecipes = recipes.GetAllRecipes();

		if (allRecipes.size() == 0) {
			cout << "아직 등록된 레시피가 없습니다." << endl;
			return;
		}


		cout << "\n--- [ 전체 레시피 목록 ] ---" << endl;

		for (size_t i = 0; i < allRecipes.size(); ++i) {
			cout << "- 물약 이름: " << allRecipes[i].potionName << endl;
			cout << "  > 필요 재료: ";

			for (size_t j = 0; j < allRecipes[i].ingredients.size(); ++j) {
				cout << allRecipes[i].ingredients[j];
				// 마지막 재료가 아니면 쉼표로 구분
				if (j < allRecipes[i].ingredients.size() - 1) {
					cout << ", ";
				}
			}

			cout << endl;
		}
				
		cout << "---------------------------\n";
	}

	void SearchasIngredients(string searching) {

		vector<PotionRecipe> result = recipes.findRecipesByIngredient(searching);

		if (result.size() == 0) {
			cout << searching << "를 필요로하는 물약은 없습니다" << endl;
			return;
		}

		for (int i = 0; i < result.size(); i++) {
			SearchasName(result[i].potionName);
		}

	}

	void SearchasName(string searching) {
		int count = stockManager.GetStock(searching);
		if (count != -1) {
			if (count == 0) {
				cout << searching << "재고가 없습니다" << endl;
			}
			else {
				stockManager.DispensePotion(searching);
				cout << searching << "지급 완료 남은갯수:" << stockManager.GetStock(searching) << endl;
			}
		}
	}

	void ReturnBottle(string name) {
		stockManager.ReturnPotion(name);
	}

};

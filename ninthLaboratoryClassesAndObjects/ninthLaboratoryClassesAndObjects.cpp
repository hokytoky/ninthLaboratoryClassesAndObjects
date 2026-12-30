/****************************************************
 * Автор:   Сабитов Ильнур                          *
 * Задание: Классы и объекты                        *
 * Вариант: 28                                      *
 ****************************************************/

#include <iostream>
#include <limits>
#include <string>

using namespace std;

class FoodStand {
private:
  string name;
  int orderCount;

public:
  FoodStand(string standName, int initialOrderCount)
    : name(standName), orderCount(initialOrderCount) {
  }

  string getName() {
    return name;
  }

  int getOrderCount() {
    return orderCount;
  }

  void acceptOrder() {
    ++orderCount;
  }

  virtual string getRecipe() {
    return "No recipe available";
  }

  virtual string describe() {
    return "Food stand " + name
      + ", orders: " + to_string(orderCount)
      + ", recipe: " + getRecipe();
  }

};

class TacoTruck : public FoodStand {
private:
  string signatureFilling;

public:
  TacoTruck(string standName, int initialOrderCount, string fillingName)
    : FoodStand(standName, initialOrderCount),
    signatureFilling(fillingName) {
  }

  string getSignatureFilling() {
    return signatureFilling;
  }

  string getRecipe() override {
    return "Cockroaches " + signatureFilling + ", and their relatives";
  }

  string describe() override {
    return "Taco truck " + getName()
      + ", orders: " + to_string(getOrderCount())
      + ", signature filling: " + signatureFilling
      + ", recipe: " + getRecipe();
  }
};

void printCard(FoodStand& stand) {
  cout << stand.describe() << '\n';
}

int main() {
  string standName;
  string fillingName;
  int orderCount;

  // Reading the data of the first object
  getline(cin, standName);
  cin >> orderCount;
  cin.ignore(
    numeric_limits<streamsize>::max(), '\n');
  getline(cin, fillingName);
  TacoTruck firstTruck(standName, orderCount, fillingName);

  // Reading the data of the second object
  getline(cin, standName);
  cin >> orderCount;
  cin.ignore(
    numeric_limits<streamsize>::max(), '\n');
  getline(cin, fillingName);
  TacoTruck secondTruck(standName, orderCount, fillingName);

  // Extra characteristics through the methods of the derived class
  cout << "First signature filling: "
    << firstTruck.getSignatureFilling() << "\n"
    << "Second signature filling: "
    << secondTruck.getSignatureFilling() << "\n";

  // Accepting an order only for the first object
  firstTruck.acceptOrder();

  // Both cards through a reference to the base class
  printCard(firstTruck);
  printCard(secondTruck);

  return 0;
}

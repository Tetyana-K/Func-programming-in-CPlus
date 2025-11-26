// 02-immutable data.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

// Немає змінюваного стану(Immutable Data)
// Дані не змінюються після створення.
// Замість зміни існуючого об’єкта створюється новий об’єкт з оновленими даними.
// Це запобігає багатьом помилкам, пов’язаним із станом програми.

// Поганий приклад — змінювані дані приводять до помилки (зломаного стану)

// Потрібно написати функцію, яка зменшує ціни (наприклад на 10%)
void applyDiscount(std::vector<double>& prices)
{
    for (double& p : prices) {
        if (p < 0) return; // зустріли погане дане,  виходимо з функції, але частину даних вже змінили
        p *= 0.9;
    }
}
vector<double> applyDiscountPure(const std::vector<double>& prices)
{
    std::vector<double> result;

    for (double p : prices) {
        if (p < 0)
            return {}; // повертаємо порожній результат, не змінюючи оригінал

        result.push_back(p * 0.9);
    }

    return result;
}
int main()
{
   cout << "2-nd: Immutable Data\n";
   vector<int> original = { 1, 2, 3 };
   vector<int> updated;

   // Створюємо новий вектор, не змінюючи оригінал, подвоєні елементи будуть розміщені у новому векторі
   transform(original.begin(), original.end(), back_inserter(updated),
       [](int x) { return x * 2; });

   cout << "Original size: " << original.size() << ", Updated size: " << updated.size() << "\n";

   cout << "Demo of broken state with mutable data:\n";
   vector<double> prices = { 100, 200, -50, 300 };
   applyDiscount(prices);

   //  частина вектора вже змінена
   for (double p : prices)
       cout << p << " ";
   cout << endl;

   cout << "\nDemo of immutable data approach:\n";
   vector<double> prices2 = { 100, 200, -50, 300 };
   vector<double> discountedPrices = applyDiscountPure(prices2);

   cout << "Original: ";    
   for (double p : prices2)
       std::cout << p << " ";

   std::cout << "\nDiscounted: ";
   for (double p : discountedPrices) std::cout << p << " ";
}


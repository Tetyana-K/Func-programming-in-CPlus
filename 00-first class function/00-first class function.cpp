// 00-first class function.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

// Функції першого класу — це коли функції в мові можна використовувати так само, як будь - які інші значення:
//   Присвоювати змінним
//   Передавати як аргументи у інші функції
//   Повертають з інших функцій
//   Зберігати у контейнерах(масиви, вектори, списки)
// Тобто функції — повноцінні об’єкти, а не просто «методи».

#include <iostream>
#include <vector>
#include <functional>

// Функції
int addOne(int x) { return x + 1; }
int square(int x) { return x * x; }

// Функція вищого порядку: приймає іншу функцію
int applyFunc(int x, std::function<int(int)> func) {
    return func(x);
}

int main() {
    // --- 1. Присвоєння функції змінній ---
	std::function<int(int)> f = addOne; // function<int(int)> - тип для функції, що приймає int та повертає int

    std::cout << f(5) << "\n"; // 6

    // --- 2. Передача функції як аргумент ---
    int res1 = applyFunc(10, addOne);   // 11
    int res2 = applyFunc(10, square);   // 100
    std::cout << res1 << " " << res2 << "\n";

    // --- 3. Зберігання функцій у контейнері ---
    std::vector<std::function<int(int)>> funcs = { addOne, square };
	std::cout << "funcs[0](22) = " << funcs[0](22) << "\n"; // 23   

    for (auto& fun : funcs) {
        std::cout << fun(3) << " "; // 4 9
    }
    std::cout << "\n";

    // --- 4. Повернення функції з іншої функції ---
    auto makeAdder = [](int n) -> std::function<int(int)> {
        return [n](int x) { return x + n; };
        };
	auto add5 = makeAdder(5); // повертає функцію, що додає 5
    std::cout << add5(10) << "\n"; // 15
	std::cout << typeid(add5).name() << "\n"; // показує тип функції

  /*  auto demo = [] (int x) -> double {
        return x * 0.5;
		};*/
}

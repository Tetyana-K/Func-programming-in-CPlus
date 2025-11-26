// 03-HOF pipeline.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
//#include <numeric>
#include <functional>
std::vector<int> map(const std::vector<int>& v, std::function<int(int)> func) {
    std::vector<int> result;
    for (int x : v) {
        result.push_back(func(x));
    }
	return result; // повертаємо новий вектор з обробленими елементами через функцію func
}

// --- FILTER: приймає вектор і предикат ---
std::vector<int> filter(const std::vector<int>& v, std::function<bool(int)> pred) {
    std::vector<int> result;
    for (int x : v) {
        if (pred(x))
            result.push_back(x);
    }
	return result; // повертаємо новий вектор з елементами, що задовольняють предикат pred
}

// --- REDUCE: приймає вектор, початкове значення та функцію комбінування ---
int reduce(const std::vector<int>& v, int init, std::function<int(int, int)> func) {
	int acc = init; // акумулятор починається з init
    for (int x : v) {
		acc = func(acc, x); // оновлюємо акумулятор за допомогою функції func
    }
    return acc;
}

int main() 
{
    std::vector<int> numbers = { 1, 2, 3, 4, 5 };

    // --- Функціональний пайплайн ---
    auto doubled = map(numbers, [](int x) { return x * 2; });
    auto filtered = filter(doubled, [](int x) { return x > 5; });
	int sum = reduce(filtered, 0, [](int acc, int x) { return acc + x; }); // буде обчислено суму відфільтрованих подвоєних чисел

    // --- OUTPUT ---
    std::cout << "Sum of doubled > 5: " << sum << "\n";
}
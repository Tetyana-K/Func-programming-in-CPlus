// 03-high order functions.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <numeric>
#include <functional>
using namespace std;

// 3. Функції вищого порядку (Higher-Order Functions)
// Функції, які приймають інші функції як аргументи або повертають функції.
// Дозволяє гнучко комбінувати поведінку.

void applyTwice(std::function<int(int)> f, int x) {
    std::cout << f(f(x)) << "\n";
}

// filter - функція вищого порядку, бо приймає іншу функцію (предикат = логічну функцію) як аргумент
vector<int> filter(const vector<int>& v, std::function<bool(int)> pred)  // результатом є новий вектор, що демонструє приницип незмінюваних даних
{
    std::vector<int> result;
    for (int x : v)
        if (pred(x))
            result.push_back(x);
    return result;
}

void demoSimplePipeline();


int main() {
	auto square = [](int x) { return x * x; }; // лямбда-функція для піднесення до квадрату, яку можна передавати іншим функціям
	cout << "Third FP principle: higher-order functions\n";
	cout << "Apply square twice to 3: ";
    applyTwice(square, 3); // (3^2)^2 = 81 HOF

    vector<int> nums = { 1, 2, 3, 4, 5, 6 };
    // передаємо різні функції у функцію вищого порядку filter
    auto evens = filter(nums, [](int x) { return x % 2 == 0; });
    auto big = filter(nums, [](int x) { return x > 3; });

	cout << "\nFiltered even numbers: ";
    for (int x : evens) cout << x << " ";  // 2 4 6
    cout << "\nFiltered numbers greater than 3: ";
    for (int x : big) cout << x << " ";    // 4 5 6

	cout << "\n\nDemo of simple data processing pipeline:\n";
	demoSimplePipeline();
}
void demoSimplePipeline()
{
    vector<int> numbers = { 1, 2, 3, 4, 5 };

    // --- MAP: подвоїмо всі числа ---
    vector<int> doubled;
    for (int x : numbers) {
		doubled.push_back(x * 2); // створюємо новий вектор З подвоєних чисел
    }
    // --- FILTER: залишимо тільки числа > 5 ---
    vector<int> filtered;
    for (int x : doubled) {
        if (x > 5)
			filtered.push_back(x); // створюємо новий вектор з відфільтрованих чисел (>5)
    }

    // --- REDUCE: підсумуємо ---
	int sum = accumulate(filtered.begin(), filtered.end(), 0); // сума відфільтрованих чисел

    // --- OUTPUT ---
    std::cout << "Original: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\nDoubled:  ";
    for (int x : doubled) std::cout << x << " ";
    std::cout << "\nFiltered: ";
    for (int x : filtered) std::cout << x << " ";
    std::cout << "\nSum: " << sum << "\n";
}
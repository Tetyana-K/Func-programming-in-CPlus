// Func programming in CPlus.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

// 1. Чиста функція = функція, яка для однакових вхідних даних завжди повертає однаковий результат і не має побічних ефектів.
int add(int a, int b) // чиста функція
{
    return a + b;
}
int globalVar = 0; // глобальна змінна  
void increaseFirst(int & a, int b) // функція з побічним ефектом, змінює свій параметр а
{
	//++globalVar; // побічний ефект - зміна глобальної змінної
    a = a + b + globalVar;
}   

int returnIncreasedFirst(int a, int b) // функція з побічним ефектом, змінює свій параметр а
{
    return a + b;
}

// Чиста функція: обчислює середнє значення
double average(const vector<int>& grades)
{
    if (grades.empty()) return 0.0;
    int sum = accumulate(grades.begin(), grades.end(), 0);
    return static_cast<double>(sum) / grades.size();
}
int main()
{
    cout << "First FP principle: pure function\n";
    int x = 5, y = 10;
    cout << "\nSum (pure function): " << add(x, y) << endl;
    
    increaseFirst(x, 2);
	cout << "Value x after increaseFirst (impure function): " << x << endl;
    cout << "Sum (impure function): " << x << endl;

	cout << "Value x after returnIncreasedFirst (pure function): " << returnIncreasedFirst(5, 2) << endl;

    return 0;
}
// Переваги чистих функцій:
//       Легкість тестування: чисті функції легше тестувати, оскільки їх вихід залежить тільки від вхідних параметрів.
//       Передбачуваність: чисті функції не мають побічних ефектів, що робить їх поведінку більш передбачуваною.
//       Паралелізм: чисті функції можна легко виконувати паралельно, оскільки вони не змінюють стан програми.

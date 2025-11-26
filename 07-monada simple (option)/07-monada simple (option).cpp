// 07-monada simple (option).cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <optional>
#include <functional>
// Монада - це структура, яка дозволяє обгортати значення і надавати спосіб послідовного застосування функцій до цих значень, зберігаючи контекст обгортки
// Монада – це контейнер для значення, який дозволяє ланцюжок обчислень, при цьому обробляючи особливі випадки
// (наприклад, відсутність значення або помилку) автоматично.
// Ключові моменти :
//      Містить значення(або нічого)
//      Дозволяє застосовувати функції до цього значення
//      Автоматично зупиняє ланцюжок, якщо значення відсутнє або помилка

// Приклад: optional type як монада
#include <optional>

// Функції, які повертають std::optional, тобто можуть повертати значення або нічого
std::optional<int> safeDivide(int x, int y) {
    if (y == 0) return std::nullopt;
    return x / y;
}

std::optional<int> addFive(int x) {
    return x + 5;
}

// Допоміжна функція “then”, як bind у монаді, bind дозволяє ланцюжок обчислень
std::optional<int> then(std::optional<int> value,
    std::function<std::optional<int>(int)> func)
{
	if (value) return func(value.value()); // якщо є значення, застосовуємо func до нього
	return std::nullopt; // інакше повертаємо нічого
}

int main() {
    // Ланцюжок обчислень
    std::optional<int> result = then(safeDivide(20, 2), addFive); // (20 / 2) + 5 = 15
    if (result) std::cout << "Result: " << result.value() << "\n";

    // Ланцюжок з діленням на 0
    std::optional<int> fail = then(safeDivide(10, 0), addFive);
    if (!fail) std::cout << "Computation failed\n";

    return 0;
}

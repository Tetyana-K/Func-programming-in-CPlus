#include <iostream>
#include <expected>
#include <string>

// std::expected - тип, який може містити значення або помилку з детальним описом
//Стандартна реалізація “монади результату” в C++ 23 preview
// Має методи для перевірки на успіх і ланцюжка обчислень
// std::unexpected - для створення об'єкта з помилкою

std::expected<int, std::string> safeDivide(int x, int y)
{
    if (y == 0) return std::unexpected("Division by zero");
    return x / y;
}

// Функція додавання 5
std::expected<int, std::string> addFive(int x) {
    return x + 5; // завжди успішно
}

// Функція множення на 2
std::expected<int, std::string> multiplyByTwo(int x) {
    return x * 2; // завжди успішно
}

// Функція множення на 2
std::expected<int, std::string> squareRoot(int x) {
    if (x < 0) return std::unexpected("Negative input");
    return static_cast<int>(std::sqrt(x));
}

int main() {
    auto result = safeDivide(10, 2);

    if (result)
    {
        std::cout << "Result: " << result.value() << "\n";
    }
    else
    {
        std::cout << "Error: " << result.error() << "\n";
    }

    auto fail = safeDivide(10, 0);
    if (!fail) std::cout << "Error: " << fail.error() << "\n";

	// Ланцюжок обчислень з використанням and_then
    auto chained = safeDivide(20, 2)
        .and_then(addFive)          // (20 / 2) + 5 = 15
        .and_then(multiplyByTwo);   // 15 * 2 = 30
    if (chained)
    {
        std::cout << "Chained Result: " << chained.value() << "\n";
    }
    else
    {
        std::cout << "Chained Error: " << chained.error() << "\n";
    }

    // Ланцюжок з помилкою
    auto chainedFail = safeDivide(10, 0)
        .and_then(addFive) // не буде виконано через помилку ділення на 0
        .and_then(multiplyByTwo) // не буде виконано
        .and_then(squareRoot); // не буде виконано
    if (!chainedFail)
    {
        std::cout << "Chained Fail Error: " << chainedFail.error() << "\n";
    }
    else
    {
        std::cout << "Chained Fail Result: " << chainedFail.value() << "\n";
	}
	return 0;
}
// safeDivide() може повернути помилку
// addFive() та multiplyByTwo() - чисті функції, завжди успішні
// and_then задає ланцюжок обчислень, який зупиняється при першій помилці
// Результат можна використовувати без if - else після кожної функції
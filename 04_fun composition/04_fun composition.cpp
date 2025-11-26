#include <iostream>
#include <functional>

int main() {
    auto add3 = [](int x) { return x + 3; };
    auto multiply2 = [](int x) { return x * 2; };

	// Функція, що компонує дві функції
    auto composed = [add3, multiply2](int x) { return multiply2(add3(x)); };

    std::cout << "Composed result: " << composed(4) << "\n"; // (4+3)*2 = 14
}

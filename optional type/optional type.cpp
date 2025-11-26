#include <iostream>
#include <optional>

// optional type — тип, який може містити значення або бути порожнім (None).
std::optional<int> safeDivide(int x, int y) {
    if (y == 0) return std::nullopt; // None
	return x / y;                     // результат ділення
}

int main() {
	// При успішному діленні буде значення
    std::optional<int> result = safeDivide(10, 2);

	if (result) // if (result.has_value())
    {
        std::cout << "Result: " << result.value() << "\n";
    }
    else {
        std::cout << "Cannot divide by zero\n";
    }

    // При спробі ділення на 0 - не буде значення
    std::optional<int> failResult = safeDivide(10, 0);
	//fail.value(); // викличе помилку, бо значення немає

//    if (!failResult) std::cout << "Division failed\n";

    if (failResult.has_value()) {
        std::cout << "Result: " << failResult.value() << "\n";
    }
    else {
        std::cout << "Cannot divide by zero\n";
	}
}

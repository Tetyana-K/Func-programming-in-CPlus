#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> numbers = { 1, 20, 3, 4, 5, 6 };

    // Лінива трансформація: подвоїти числа, потім вибрати > 5
    auto lazyView = numbers
		| std::views::transform([](int x) { return x * 2; }) // MAP
		| std::views::filter([](int x) { return x > 5; }); // FILTER
	// операція | означає "передати в"
	// view - це не вектор, а "вигляд" (view), який обчислюється ліниво, 
    // всередині view зберігається лише посилання на оригінальний вектор numbers (точніше ітератор )

    // Обчислення відбувається ТІЛЬКИ під час ітерації
    for (int x : lazyView) {
        std::cout << x << " ";
    }
    std::cout << "\n";
}

//auto v2 = v | std::views::filter(f);     // з pipe
// те саме
//auto v2 = std::views::filter(f)(v);      // без pipe
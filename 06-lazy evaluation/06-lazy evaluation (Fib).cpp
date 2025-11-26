#include <iostream>
#include <ranges>

// Ліниві обчислення(Lazy Evaluation)
// Обчислення відбувається тільки тоді, коли результат потрібен.
//Зменшує витрати ресурсів та дозволяє працювати з потенційно нескінченними структурами даних.

#include <iostream>

// Не обчислюємо весь ряд Фібоначі одразу
// Кожен виклик get() повертає наступне число
// використовуємо внутрішній стан a і b, але зовнішній стан(ряд чисел) не створюється повністю

struct LazyFibonacci {
    int a = 0;  // перше число
    int b = 1;  // друге число

    // Повертає наступне число ряду при кожному виклику
    int get() {
        int current = a; //  a  b  next
        int next = a + b;
        a = b;
        b = next;
        return current;
    }
};

int main2() {
    LazyFibonacci fib;

    std::cout << "Перші 10 чисел Фібоначі:\n";
    for (int i = 0; i < 10; ++i) {
        std::cout << fib.get() << " ";
    }
    std::cout << "\n";

    return 0;
}
// Приклад з використанням C++20 Ranges для лінивих обчислень


int main() {
    auto nums = std::views::iota(1) | std::views::filter([](int x) { return x % 2 == 0; });
    auto firstFive = nums | std::views::take(5);

    for (int x : firstFive) std::cout << x << " "; // 2 4 6 8 10
}

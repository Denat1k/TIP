// Контрольная работа №2, задание №3. Вариант 11.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: функция, проверяющая, является ли число простым.
// Простое число - больше 1 и делится только на 1 и на себя (2, 3, 5, 7, 11, ...).

#include <iostream>

// long long - целое на 64 бита (до ~9*10^18), чтобы можно было проверить большие числа.
bool isPrime(long long number)
{
    // 0, 1 и отрицательные числа простыми не являются
    if (number < 2)
        return false;

    // Делители проверяем только до корня из числа:
    // если number = a * b и a > sqrt(number), то b < sqrt(number) - его бы мы уже нашли.
    // Условие divisor * divisor <= number - это то же, что divisor <= sqrt(number),
    // но без дробных чисел и подключения cmath.
    for (long long divisor = 2; divisor * divisor <= number; ++divisor)
        if (number % divisor == 0)   // % - остаток от деления; 0 = делится нацело
            return false;            // нашли делитель - число составное

    return true;                     // делителей не нашли - простое
}

int main()
{
    long long number;
    std::cout << "Введите число: ";
    std::cin >> number;
    std::cout << number << (isPrime(number) ? " - простое" : " - не простое") << std::endl;
    return 0;
}

// Примеры: 17 -> простое; 21 -> не простое (3 * 7); 1 -> не простое.
// Сложность: O(sqrt(n)).
// Запуск: clang++ -std=c++17 zadanie3.cpp -o z3 && ./z3

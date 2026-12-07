// Контрольная работа №3, задание №3. Вариант 10.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: считать целое число и вывести его квадрат и куб.

#include <iostream>   // cin, cout - ввод и вывод

int main()
{
    // long long - большой целый тип (до ~9 * 10^18).
    // Обычный int (до ~2 * 10^9) переполнился бы уже на кубе числа 1300.
    long long n;

    std::cout << "Введите целое число: ";

    // Проверка ввода: если ввели не число (например "abc"), cin вернёт ошибку
    if (!(std::cin >> n)) {
        std::cout << "Ошибка: нужно ввести целое число" << std::endl;
        return 1;
    }

    long long square = n * n;       // квадрат: n^2
    long long cube = n * n * n;      // куб: n^3

    std::cout << "Квадрат: " << square << std::endl;
    std::cout << "Куб: " << cube << std::endl;
    return 0;
}

// Запуск на macOS: clang++ -std=c++17 zadanie3.cpp -o zadanie3 && ./zadanie3

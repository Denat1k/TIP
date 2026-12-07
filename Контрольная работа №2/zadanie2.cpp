// Контрольная работа №2, задание №2. Вариант 11.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: в двумерном массиве (матрице) отсортировать каждую строку по возрастанию.

#include <iostream>
#include <vector>
#include <utility>    // std::swap - поменять два значения местами

// using - псевдоним типа, чтобы не писать каждый раз длинное имя.
// Матрица = вектор строк, каждая строка = вектор чисел.
using Matrix = std::vector<std::vector<int>>;

// Сортировка пузырьком одной строки.
// Идея: проходим по строке и меняем соседние элементы, если левый больше правого.
// После каждого прохода самый большой элемент "всплывает" в конец,
// поэтому на следующем проходе конец (последние i элементов) уже не трогаем: j + 1 < size - i.
// row передаётся по ссылке (&) - сортируем саму строку матрицы, а не копию.
void sortRow(std::vector<int>& row)
{
    for (size_t i = 0; i + 1 < row.size(); ++i)          // проходов: size - 1
        for (size_t j = 0; j + 1 < row.size() - i; ++j)  // сравниваем соседей j и j+1
            if (row[j] > row[j + 1])
                std::swap(row[j], row[j + 1]);
}
// Почему "i + 1 < size", а не "i < size - 1": size_t беззнаковый, и если size = 0,
// то size - 1 даст огромное число, а не -1. Так безопаснее.

// Вывод матрицы. const auto& - берём строку по ссылке без копирования, менять не будем.
void printMatrix(const Matrix& matrix)
{
    for (const auto& row : matrix) {
        for (int value : row)
            std::cout << value << ' ';
        std::cout << std::endl;      // после каждой строки - перевод строки
    }
}

int main()
{
    int rows, cols;
    std::cout << "Введите число строк и столбцов: ";
    std::cin >> rows >> cols;
    if (rows <= 0 || cols <= 0) {
        std::cout << "Размеры должны быть положительными" << std::endl;
        return 1;
    }

    // Создаём матрицу rows x cols: rows строк, каждая - вектор из cols нулей
    Matrix matrix(rows, std::vector<int>(cols));

    std::cout << "Введите элементы построчно:" << std::endl;
    for (auto& row : matrix)         // внешний цикл - по строкам
        for (int& value : row)       // внутренний - по элементам строки
            std::cin >> value;

    // Сортируем каждую строку отдельно
    for (auto& row : matrix)
        sortRow(row);

    std::cout << "Результат:" << std::endl;
    printMatrix(matrix);
    return 0;
}

// Пример: 2 3 / 3 1 2 / 9 7 8  ->  1 2 3 / 7 8 9
// Сложность пузырька: O(m^2) на строку длины m, всего O(n * m^2).
// Можно было бы std::sort(row.begin(), row.end()), но пузырёк показывает сам алгоритм.
// Запуск: clang++ -std=c++17 zadanie2.cpp -o z2 && ./z2

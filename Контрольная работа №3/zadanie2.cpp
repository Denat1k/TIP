// Контрольная работа №3, задание №2. Вариант 11.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: прочитать из файла employees.txt сотрудников (фамилия и зарплата в каждой строке),
// найти сотрудника с максимальной зарплатой и записать его в новый файл max_salary.txt.

#include <fstream>    // работа с файлами: ifstream (чтение), ofstream (запись)
#include <iostream>
#include <string>     // std::string - строка

int main()
{
    // Открываем файл на чтение. Файл должен лежать в той же папке, откуда запускаем программу.
    std::ifstream input("employees.txt");

    // Если файл не открылся (нет файла, нет прав) - input в условии даёт false
    if (!input) {
        std::cout << "Не удалось открыть employees.txt" << std::endl;
        return 1;
    }

    std::string name, bestName;     // текущая фамилия и фамилия лучшего
    double salary, bestSalary = 0;  // текущая зарплата и максимальная
    bool found = false;             // нашли ли хоть одного сотрудника

    // input >> name >> salary читает из файла слово и число (как cin, только из файла).
    // Пока чтение удаётся - цикл продолжается; в конце файла вернётся false и цикл остановится.
    while (input >> name >> salary) {
        // Классический поиск максимума: первого берём сразу (!found),
        // дальше заменяем, если зарплата больше текущего максимума.
        if (!found || salary > bestSalary) {
            bestName = name;
            bestSalary = salary;
            found = true;
        }
    }

    // Если в файле не было ни одной записи
    if (!found) {
        std::cout << "Файл пуст" << std::endl;
        return 1;
    }

    // Открываем (создаём) файл на запись. Если он уже есть - перезапишется.
    std::ofstream output("max_salary.txt");
    output << bestName << ' ' << bestSalary << std::endl;   // пишем в файл так же, как в cout

    std::cout << "Максимальная зарплата: " << bestName << ' ' << bestSalary << std::endl;
    return 0;
    // Файлы закрываются сами, когда input/output выходят из области видимости (конец main).
}

// Для employees.txt из папки результат: Петрова 120000
// Запуск: clang++ -std=c++17 zadanie2.cpp -o z2 && ./z2

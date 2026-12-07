// Контрольная работа №3, задание №3. Вариант 11.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: ввести строку и вывести её в верхнем регистре (все буквы заглавные).

#include <cctype>     // std::toupper - перевод одного символа в верхний регистр
#include <iostream>
#include <string>

// Строку принимаем по значению (копию), меняем копию и возвращаем её.
std::string toUpperCase(std::string text)
{
    // Перебираем каждый символ по ссылке (&), чтобы менять прямо в строке
    for (char& symbol : text)
        // toupper принимает unsigned char, поэтому сначала приводим символ к нему
        // (иначе для символов с кодом > 127 было бы неопределённое поведение),
        // а результат (int) приводим обратно к char.
        // static_cast<тип>(значение) - явное преобразование типа.
        symbol = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    return text;
}

int main()
{
    std::string line;
    std::cout << "Введите строку: ";

    // getline читает всю строку целиком, включая пробелы.
    // Обычный cin >> line прочитал бы только до первого пробела.
    std::getline(std::cin, line);

    std::cout << toUpperCase(line) << std::endl;
    return 0;
}

// Пример: "hello world" -> "HELLO WORLD".
// Ограничение: toupper работает только с латиницей; русские буквы в UTF-8 занимают 2 байта
// и так не переводятся (для них нужен wstring/locale).
// Запуск: clang++ -std=c++17 zadanie3.cpp -o z3 && ./z3

// Контрольная работа №3, задание №2. Вариант 10.
// Клоков Иван Николаевич, ЭФБО-07-26
// Задача: считать список имён из файла, сгенерировать случайный пароль
// для каждого имени и записать пары "имя пароль" в новый файл.
//
// Входной файл:  names.txt      (одно имя на строке)
// Выходной файл: passwords.txt  (имя и его пароль)

#include <iostream>   // cout - вывод на экран
#include <fstream>    // ifstream (чтение файла), ofstream (запись в файл)
#include <string>     // string - строки
#include <random>     // random_device, mt19937 - генератор случайных чисел

// Генерирует случайный пароль заданной длины
std::string generatePassword(int length)
{
    // Набор символов, из которых собирается пароль
    const std::string symbols =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%&*";

    // static - генератор создаётся один раз и не пересоздаётся при каждом вызове.
    // random_device даёт случайное "зерно", mt19937 - сам генератор (вихрь Мерсенна).
    static std::mt19937 generator(std::random_device{}());

    // Равномерно выбираем индекс от 0 до последнего символа набора
    std::uniform_int_distribution<int> distribution(0, symbols.size() - 1);

    std::string password;
    for (int i = 0; i < length; i++)
        password += symbols[distribution(generator)];   // добавляем случайный символ
    return password;
}

int main()
{
    // Открываем входной файл для чтения
    std::ifstream input("names.txt");
    if (!input) {   // если файл не открылся (нет файла) - сообщаем и выходим
        std::cout << "Не удалось открыть файл names.txt" << std::endl;
        return 1;
    }

    // Открываем (создаём) выходной файл для записи
    std::ofstream output("passwords.txt");

    std::string name;
    int count = 0;   // сколько паролей сгенерировали

    // getline читает файл построчно: одна строка = одно имя
    while (std::getline(input, name)) {
        if (name.empty())        // пустые строки пропускаем
            continue;

        std::string password = generatePassword(10);   // пароль из 10 символов
        output << name << " " << password << std::endl; // пишем в файл
        std::cout << name << " -> " << password << std::endl; // и на экран
        count++;
    }

    std::cout << "Готово. Паролей записано в passwords.txt: " << count << std::endl;
    return 0;   // файлы закроются сами в конце программы
}

// Запуск на macOS: clang++ -std=c++17 zadanie2.cpp -o zadanie2 && ./zadanie2

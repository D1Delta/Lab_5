#include <clocale>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Task.h"

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");
#endif
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nМЕНЮ (Вариант 16)\n"
                  << "1. Задание 1 (Бинарный: первая и последняя цифры совпадают)\n"
                  << "2. Задание 2 (Бинарный: матрица n x n, замена по первой цифре)\n"
                  << "3. Задание 3 (Структуры: кубики — возраст и средняя стоимость)\n"
                  << "4. Задание 4 (Текст в столбик: уменьшить в k раз)\n"
                  << "5. Задание 5 (Текст в строку: первый + максимальный)\n"
                  << "6. Задание 6 (Текст: строки с 1-й или 2-й заданной буквой)\n"
                  << "0. Выход\n";

        choice = Task::inputInt("Выберите задание: ", 0, 6);

        switch (choice) {
            case 1: {
                int count = Task::inputInt(
                    "Сколько чисел сгенерировать (1-50)? ", 1, 50);
                int minVal = Task::inputInt("Минимум: ", -1000, 1000);
                int maxVal = Task::inputInt("Максимум: ", minVal, 1000);

                if (Task::fillBinaryFile("task1_in.bin", count, minVal,
                                         maxVal)) {
                    Task::task1Run("task1_in.bin", "task1_out.bin");
                }
                break;
            }
            case 2: {
                int count = Task::inputInt(
                    "Сколько чисел записать в бинарный файл (1-100)? ", 1, 100);
                int minVal = Task::inputInt("Минимум: ", -100, 100);
                int maxVal = Task::inputInt("Максимум: ", minVal, 100);
                int n = Task::inputInt("Введите размер матрицы n (1-20): ", 1,
                                       20);
                int digit = Task::inputInt("Введите цифру (0-9): ", 0, 9);

                if (Task::fillBinaryFile("task2.bin", count, minVal, maxVal)) {
                    Task::task2Run("task2.bin", n, digit);
                }
                break;
            }
            case 3: {
                if (Task::fillToysFile("task3.bin")) {
                    Task::task3Run("task3.bin");
                }
                break;
            }
            case 4: {
                int count = Task::inputInt(
                    "Сколько чисел записать в столбик (1-50)? ", 1, 50);
                int minVal = Task::inputInt("Минимум: ", -1000, 1000);
                int maxVal = Task::inputInt("Максимум: ", minVal, 1000);
                double k = Task::inputNonZeroDouble(
                    "Введите число k (не равное 0): ", -1000.0, 1000.0);

                if (Task::fillTextFileNumbers("task4_in.txt", count, minVal,
                                              maxVal)) {
                    Task::task4Run("task4_in.txt", "task4_out.txt", k);
                }
                break;
            }
            case 5: {
                int rows = Task::inputInt("Сколько строк (1-20)? ", 1, 20);
                int cols =
                    Task::inputInt("Сколько чисел в строке (1-20)? ", 1, 20);
                int minVal = Task::inputInt("Минимум: ", -1000, 1000);
                int maxVal = Task::inputInt("Максимум: ", minVal, 1000);

                if (Task::fillTextFileMulti("task5_in.txt", rows, cols, minVal,
                                            maxVal)) {
                    Task::task5Run("task5_in.txt");
                }
                break;
            }
            case 6: {
                std::string inFile = Task::inputExistingFile(
                    "Введите имя существующего текстового файла: ");
                std::string letter = Task::inputLetter("Введите букву: ");

                Task::task6Run(inFile, "task6_out.txt", letter);
                break;
            }
            case 0: {
                std::cout << "Выход\n";
                break;
            }
        }
    }

    return 0;
}

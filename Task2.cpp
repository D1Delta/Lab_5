#include "Task.h"
#include <fstream>
#include <iostream>

bool Task::readMatrixFromFile(const std::string& filename, int a[20][20],
                              int n) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        std::cout << "Не удалось открыть файл!\n";
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = 0;
            int x = 0;
            if (in.read(reinterpret_cast<char*>(&x), sizeof(int))) {
                a[i][j] = x;
            }
        }
    }
    in.close();
    return true;
}

void Task::replaceStartingWithDigit(int a[20][20], int n, int digit) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (getFirstDigit(a[i][j]) == digit) {
                a[i][j] = digit;
            }
        }
    }
}

void Task::printMatrix(const int a[20][20], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << a[i][j] << "\t";
        }
        std::cout << std::endl;
    }
}

void Task::task2Run(const std::string& filename, int n, int digit) {
    if (filename.empty()) {
        std::cout << "Ошибка: имя файла не может быть пустым!\n";
        return;
    }
    if (n <= 0 || n > 20) {
        std::cout << "Некорректный размер матрицы!\n";
        return;
    }
    if (digit < 0 || digit > 9) {
        std::cout << "Некорректная цифра!\n";
        return;
    }

    int a[20][20] = {0};
    if (!readMatrixFromFile(filename, a, n)) {
        return;
    }

    std::cout << "\nИсходная матрица:\n";
    printMatrix(a, n);

    replaceStartingWithDigit(a, n, digit);

    std::cout << "\nМатрица после замены элементов, начинающихся с цифры "
              << digit << ":\n";
    printMatrix(a, n);
}

#include "Task.h"
#include <fstream>
#include <iostream>

bool Task::calcSumFirstAndMaxText(const std::string& filename, int& first,
                                  int& maxVal) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cout << "Не удалось открыть файл!\n";
        return false;
    }

    std::cout << "\nСодержимое файла:\n";
    std::string line;
    while (std::getline(in, line)) {
        std::cout << line << std::endl;
    }

    in.clear();
    in.seekg(0);

    int x = 0;
    bool isFirst = true;

    while (in >> x) {
        if (isFirst) {
            first = x;
            maxVal = x;
            isFirst = false;
        } else if (x > maxVal) {
            maxVal = x;
        }
    }
    in.close();

    if (isFirst) {
        std::cout << "Файл пуст!\n";
        return false;
    }

    return true;
}

void Task::task5Run(const std::string& filename) {
    if (filename.empty()) {
        std::cout << "Ошибка: имя файла не может быть пустым!\n";
        return;
    }

    int first = 0;
    int maxVal = 0;

    if (!calcSumFirstAndMaxText(filename, first, maxVal)) {
        return;
    }

    std::cout << "\nПервый элемент: " << first << std::endl;
    std::cout << "Максимальный элемент: " << maxVal << std::endl;
    std::cout << "Сумма (первый + максимальный): " << first + maxVal
              << std::endl;
}

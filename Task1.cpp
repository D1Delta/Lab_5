#include "Task.h"
#include <fstream>
#include <iostream>

int Task::copySameFirstLastDigitBinary(const std::string& inFilename,
                                       const std::string& outFilename) {
    std::ifstream in(inFilename, std::ios::binary);
    std::ofstream out(outFilename, std::ios::binary | std::ios::trunc);
    if (!in.is_open() || !out.is_open()) {
        std::cout << "Не удалось открыть файлы!\n";
        return -1;
    }

    int x = 0;
    int count = 0;
    while (in.read(reinterpret_cast<char*>(&x), sizeof(int))) {
        if (getFirstDigit(x) == getLastDigit(x)) {
            out.write(reinterpret_cast<const char*>(&x), sizeof(int));
            count++;
        }
    }

    in.close();
    out.close();
    return count;
}

void Task::task1Run(const std::string& inFilename,
                    const std::string& outFilename) {
    if (inFilename.empty() || outFilename.empty()) {
        std::cout << "Ошибка: имена файлов не могут быть пустыми!\n";
        return;
    }

    printBinaryFile(inFilename);

    int copied = copySameFirstLastDigitBinary(inFilename, outFilename);
    if (copied < 0) {
        return;
    }

    if (copied == 0) {
        std::cout << "Чисел, начинающихся и заканчивающихся на одну и ту же "
                     "цифру, не найдено.\n";
    } else {
        std::cout << "Найдено и записано чисел: " << copied << std::endl;
        printBinaryFile(outFilename);
    }
}

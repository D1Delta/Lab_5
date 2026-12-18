#include "Task.h"
#include <fstream>
#include <iostream>

int Task::copyLinesWithFirstOrSecondLetter(const std::string& inFilename,
                                           const std::string& outFilename,
                                           const std::string& letter) {
    std::ifstream in(inFilename);
    std::ofstream out(outFilename, std::ios::trunc);
    if (!in.is_open() || !out.is_open()) {
        std::cout << "Ошибка открытия файлов!\n";
        return -1;
    }

    std::size_t targetPos = 0;
    char32_t targetCp = 0;
    if (!decodeUtf8Char(letter, targetPos, targetCp) || !isLetter(targetCp)) {
        std::cout << "Ошибка: некорректная буква!\n";
        return -1;
    }
    targetCp = toLowerLetter(targetCp);

    std::string line;
    int count = 0;
    bool firstLine = true;
    std::cout << "\nПодходящие строки (записаны в " << outFilename << "):\n";

    while (std::getline(in, line)) {
        if (firstLine) {
            firstLine = false;
            if (line.size() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line.erase(0, 3);
            }
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::size_t pos = 0;
        char32_t cp = 0;
        int letterIndex = 0;
        bool matched = false;

        while (decodeUtf8Char(line, pos, cp)) {
            if (isLetter(cp)) {
                letterIndex++;
                if (toLowerLetter(cp) == targetCp) {
                    matched = true;
                    break;
                }
                if (letterIndex == 2) {
                    break;
                }
            }
        }

        if (matched) {
            out << line << '\n';
            std::cout << line << std::endl;
            count++;
        }
    }

    in.close();
    out.close();
    return count;
}

void Task::task6Run(const std::string& inFilename,
                    const std::string& outFilename,
                    const std::string& letter) {
    if (inFilename.empty() || outFilename.empty()) {
        std::cout << "Ошибка: имена файлов не могут быть пустыми!\n";
        return;
    }

    int copied =
        copyLinesWithFirstOrSecondLetter(inFilename, outFilename, letter);
    if (copied == 0) {
        std::cout << "Таких строк нет\n";
    }
}

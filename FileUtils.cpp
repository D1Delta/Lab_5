#include "Task.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

int Task::inputInt(const std::string& msg, int minVal, int maxVal) {
    int x;
    while (true) {
        std::cout << msg;
        if (std::cin >> x && std::cin.peek() == '\n' && x >= minVal &&
            x <= maxVal) {
            std::cin.ignore(10000, '\n');
            return x;
        }
        std::cout << "Ошибка! Введите целое число от " << minVal << " до "
                  << maxVal << "\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

double Task::inputDouble(const std::string& msg, double minVal, double maxVal) {
    double x;
    while (true) {
        std::cout << msg;
        if (std::cin >> x && std::cin.peek() == '\n' && x >= minVal &&
            x <= maxVal) {
            std::cin.ignore(10000, '\n');
            return x;
        }
        std::cout << "Ошибка! Введите число от " << minVal << " до " << maxVal
                  << ".\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

double Task::inputNonZeroDouble(const std::string& msg, double minVal,
                                double maxVal) {
    double x;
    while (true) {
        std::cout << msg;
        if (std::cin >> x && std::cin.peek() == '\n' && x >= minVal &&
            x <= maxVal && std::fabs(x) > 1e-12) {
            std::cin.ignore(10000, '\n');
            return x;
        }
        std::cout << "Ошибка! Введите ненулевое число от " << minVal << " до "
                  << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

std::string Task::inputExistingFile(const std::string& msg) {
    std::string filename;
    while (true) {
        std::cout << msg;
        std::getline(std::cin, filename);

        if (!filename.empty() && filename.back() == '\r') {
            filename.pop_back();
        }

        if (!filename.empty()) {
            std::ifstream test(filename);
            if (test.is_open()) {
                test.close();
                return filename;
            }
        }
        std::cout << "Ошибка! Файл не найден\n";
    }
}

std::string Task::inputLetter(const std::string& msg) {
    std::string input;
    while (true) {
        std::cout << msg;
        std::getline(std::cin, input);

        if (!input.empty() && input.back() == '\r') {
            input.pop_back();
        }

        std::size_t pos = 0;
        char32_t cp = 0;
        if (!input.empty() && decodeUtf8Char(input, pos, cp) &&
            pos == input.size() && isLetter(cp)) {
            return input;
        }
        std::cout << "Ошибка! Введите ровно одну букву (кириллица или латиница)\n";
    }
}

int Task::getFirstDigit(int x) {
    long long val = std::llabs(static_cast<long long>(x));
    while (val >= 10) {
        val /= 10;
    }
    return static_cast<int>(val);
}

int Task::getLastDigit(int x) {
    long long val = std::llabs(static_cast<long long>(x));
    return static_cast<int>(val % 10);
}

bool Task::decodeUtf8Char(const std::string& s, std::size_t& pos,
                          char32_t& cp) {
    if (pos >= s.size()) {
        return false;
    }

    unsigned char c0 = static_cast<unsigned char>(s[pos]);
    if ((c0 & 0x80) == 0) {
        cp = c0;
        pos += 1;
        return true;
    }
    if ((c0 & 0xE0) == 0xC0 && pos + 1 < s.size()) {
        unsigned char c1 = static_cast<unsigned char>(s[pos + 1]);
        if ((c1 & 0xC0) == 0x80) {
            cp = (static_cast<char32_t>(c0 & 0x1F) << 6) |
                 static_cast<char32_t>(c1 & 0x3F);
            pos += 2;
            return true;
        }
    }
    if ((c0 & 0xF0) == 0xE0 && pos + 2 < s.size()) {
        unsigned char c1 = static_cast<unsigned char>(s[pos + 1]);
        unsigned char c2 = static_cast<unsigned char>(s[pos + 2]);
        if ((c1 & 0xC0) == 0x80 && (c2 & 0xC0) == 0x80) {
            cp = (static_cast<char32_t>(c0 & 0x0F) << 12) |
                 (static_cast<char32_t>(c1 & 0x3F) << 6) |
                 static_cast<char32_t>(c2 & 0x3F);
            pos += 3;
            return true;
        }
    }
    if ((c0 & 0xF8) == 0xF0 && pos + 3 < s.size()) {
        unsigned char c1 = static_cast<unsigned char>(s[pos + 1]);
        unsigned char c2 = static_cast<unsigned char>(s[pos + 2]);
        unsigned char c3 = static_cast<unsigned char>(s[pos + 3]);
        if ((c1 & 0xC0) == 0x80 && (c2 & 0xC0) == 0x80 &&
            (c3 & 0xC0) == 0x80) {
            cp = (static_cast<char32_t>(c0 & 0x07) << 18) |
                 (static_cast<char32_t>(c1 & 0x3F) << 12) |
                 (static_cast<char32_t>(c2 & 0x3F) << 6) |
                 static_cast<char32_t>(c3 & 0x3F);
            pos += 4;
            return true;
        }
    }

    cp = c0;
    pos += 1;
    return true;
}

bool Task::isLetter(char32_t cp) {
    return (cp >= U'A' && cp <= U'Z') || (cp >= U'a' && cp <= U'z') ||
           (cp >= 0x0410 && cp <= 0x044F) || cp == 0x0401 || cp == 0x0451;
}

char32_t Task::toLowerLetter(char32_t cp) {
    if (cp >= U'A' && cp <= U'Z') {
        return cp + 0x20;
    }
    if (cp >= 0x0410 && cp <= 0x042F) {
        return cp + 0x20;
    }
    if (cp == 0x0401) {
        return 0x0451;
    }
    return cp;
}

bool Task::containsIgnoreCaseUtf8(const std::string& text,
                                  const std::string& pattern) {
    std::vector<char32_t> textCp;
    std::size_t pos = 0;
    char32_t cp = 0;
    while (decodeUtf8Char(text, pos, cp)) {
        textCp.push_back(toLowerLetter(cp));
    }

    std::vector<char32_t> patCp;
    pos = 0;
    while (decodeUtf8Char(pattern, pos, cp)) {
        patCp.push_back(toLowerLetter(cp));
    }

    if (patCp.empty()) {
        return true;
    }

    return std::search(textCp.begin(), textCp.end(), patCp.begin(),
                       patCp.end()) != textCp.end();
}

bool Task::fillBinaryFile(const std::string& filename, int count, int minVal,
                          int maxVal) {
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия файла " << filename << std::endl;
        return false;
    }

    for (int i = 0; i < count; i++) {
        int x = minVal + std::rand() % (maxVal - minVal + 1);
        out.write(reinterpret_cast<const char*>(&x), sizeof(int));
    }

    out.close();
    return true;
}

void Task::printBinaryFile(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        std::cout << "Не удалось открыть файл " << filename << std::endl;
        return;
    }

    int x = 0;
    std::cout << "\nЧисла в файле \"" << filename << "\": ";
    bool hasAny = false;
    while (in.read(reinterpret_cast<char*>(&x), sizeof(int))) {
        std::cout << x << " ";
        hasAny = true;
    }
    if (!hasAny) {
        std::cout << "(пусто)";
    }
    std::cout << std::endl;
    in.close();
}

bool Task::fillTextFileNumbers(const std::string& filename, int count,
                               int minVal, int maxVal) {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия файла " << filename << std::endl;
        return false;
    }

    for (int i = 0; i < count; i++) {
        int x = minVal + std::rand() % (maxVal - minVal + 1);
        out << x << '\n';
    }

    out.close();
    return true;
}

bool Task::fillTextFileMulti(const std::string& filename, int rows, int cols,
                             int minVal, int maxVal) {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия файла " << filename << std::endl;
        return false;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int x = minVal + std::rand() % (maxVal - minVal + 1);
            out << x << " ";
        }
        out << '\n';
    }

    out.close();
    return true;
}

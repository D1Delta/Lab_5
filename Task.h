#ifndef TASK_H
#define TASK_H

#include <cstddef>
#include <string>
#include "Toy.h"

class Task {
 public:
    static int inputInt(const std::string& msg, int minVal, int maxVal);
    static double inputDouble(const std::string& msg, double minVal,
                              double maxVal);
    static double inputNonZeroDouble(const std::string& msg, double minVal,
                                     double maxVal);
    static std::string inputExistingFile(const std::string& msg);
    static std::string inputLetter(const std::string& msg);

    static bool fillBinaryFile(const std::string& filename, int count,
                               int minVal, int maxVal);
    static void printBinaryFile(const std::string& filename);
    static bool fillToysFile(const std::string& filename);
    static bool fillTextFileNumbers(const std::string& filename, int count,
                                    int minVal, int maxVal);
    static bool fillTextFileMulti(const std::string& filename, int rows,
                                  int cols, int minVal, int maxVal);

    static void task1Run(const std::string& inFilename,
                         const std::string& outFilename);
    static void task2Run(const std::string& filename, int n, int digit);
    static void task3Run(const std::string& filename);
    static void task4Run(const std::string& inFilename,
                         const std::string& outFilename, double k);
    static void task5Run(const std::string& filename);
    static void task6Run(const std::string& inFilename,
                         const std::string& outFilename,
                         const std::string& letter);

 private:
    static int getFirstDigit(int x);
    static int getLastDigit(int x);

    static bool decodeUtf8Char(const std::string& s, std::size_t& pos,
                               char32_t& cp);
    static bool isLetter(char32_t cp);
    static char32_t toLowerLetter(char32_t cp);
    static bool containsIgnoreCaseUtf8(const std::string& text,
                                       const std::string& pattern);

    static int copySameFirstLastDigitBinary(const std::string& inFilename,
                                            const std::string& outFilename);

    static bool readMatrixFromFile(const std::string& filename, int a[20][20],
                                   int n);
    static void replaceStartingWithDigit(int a[20][20], int n, int digit);
    static void printMatrix(const int a[20][20], int n);

    static bool divideElementsByK(const std::string& inFilename,
                                  const std::string& outFilename, double k);
    static bool calcSumFirstAndMaxText(const std::string& filename, int& first,
                                       int& maxVal);
    static int copyLinesWithFirstOrSecondLetter(const std::string& inFilename,
                                                const std::string& outFilename,
                                                const std::string& letter);
};

#endif

#include "Task.h"
#include <cmath>
#include <fstream>
#include <iostream>

bool Task::divideElementsByK(const std::string& inFilename,
                             const std::string& outFilename, double k) {
    if (std::fabs(k) < 1e-12) {
        std::cout << "Ошибка: делитель k не может быть равен 0!\n";
        return false;
    }

    std::ifstream in(inFilename);
    std::ofstream out(outFilename, std::ios::trunc);
    if (!in.is_open() || !out.is_open()) {
        std::cout << "Ошибка открытия файлов\n";
        return false;
    }

    int x = 0;
    std::cout << "\nБыло -> Стало (уменьшено в " << k << " раз):\n";
    while (in >> x) {
        double res = static_cast<double>(x) / k;
        if (res == 0.0) {
            res = 0.0;
        }
        out << res << '\n';
        std::cout << x << " -> " << res << std::endl;
    }

    in.close();
    out.close();
    return true;
}

void Task::task4Run(const std::string& inFilename,
                    const std::string& outFilename, double k) {
    if (inFilename.empty() || outFilename.empty()) {
        std::cout << "Ошибка: имена файлов не могут быть пустыми!\n";
        return;
    }

    divideElementsByK(inFilename, outFilename, k);
}

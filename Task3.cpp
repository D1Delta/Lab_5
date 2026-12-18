#include "Task.h"
#include "Toy.h"
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>

bool Task::fillToysFile(const std::string& filename) {
    int count = inputInt("Сколько игрушек записать в файл (1-20)? ", 1, 20);

    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия файла " << filename << std::endl;
        return false;
    }

    for (int i = 0; i < count; i++) {
        Toy t{};
        std::cout << "\nИгрушка №" << i + 1 << std::endl;

        while (true) {
            std::cout << "Название: ";
            std::cin.getline(t.name, sizeof(t.name));
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
            std::size_t len = std::strlen(t.name);
            if (len > 0 && t.name[len - 1] == '\r') {
                t.name[len - 1] = '\0';
            }
            if (t.name[0] != '\0') {
                break;
            }
            std::cout << "Название не может быть пустым!\n";
        }

        t.price = inputDouble("Цена (руб): ", 1.0, 100000.0);
        t.minAge = inputInt("Минимальный возраст (0-18): ", 0, 18);
        t.maxAge = inputInt("Максимальный возраст: ", t.minAge, 18);

        out.write(reinterpret_cast<const char*>(&t), sizeof(Toy));
    }

    out.close();
    return true;
}

void Task::task3Run(const std::string& filename) {
    if (filename.empty()) {
        std::cout << "Ошибка: имя файла не может быть пустым!\n";
        return;
    }

    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        std::cout << "Не удалось открыть файл!\n";
        return;
    }

    Toy t{};
    int count = 0;
    double sumPrice = 0.0;
    int overallMinAge = 0;
    int overallMaxAge = 0;

    std::cout << "\nНайденные кубики:\n";
    while (in.read(reinterpret_cast<char*>(&t), sizeof(Toy))) {
        t.name[sizeof(t.name) - 1] = '\0';
        if (containsIgnoreCaseUtf8(t.name, "кубик")) {
            std::cout << t.name << " — возраст от " << t.minAge << " до "
                      << t.maxAge << " лет, цена: " << t.price << " руб\n";
            if (count == 0) {
                overallMinAge = t.minAge;
                overallMaxAge = t.maxAge;
            } else {
                if (t.minAge < overallMinAge) {
                    overallMinAge = t.minAge;
                }
                if (t.maxAge > overallMaxAge) {
                    overallMaxAge = t.maxAge;
                }
            }
            sumPrice += t.price;
            count++;
        }
    }
    in.close();

    if (count == 0) {
        std::cout << "Кубики в файле не найдены.\n";
        return;
    }

    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrec = std::cout.precision();

    std::cout << "\nВозрастные границы для кубиков: от " << overallMinAge
              << " до " << overallMaxAge << " лет\n";
    std::cout << "Средняя стоимость кубиков: " << std::fixed
              << std::setprecision(2) << (sumPrice / count) << " руб\n";

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrec);
}

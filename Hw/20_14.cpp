#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <algorithm>

// Структура, що представляє ОДИН запис у бінарному файлі
struct GradeRecord {
    std::string lastName;  // Прізвище
    std::string initials;  // Ініціали
    int studentClass;      // Клас
    std::string subject;   // Назва предмета
    int grade;             // Оцінка (1-12)
};

// Допоміжна структура для збереження всіх оцінок конкретного учня
struct StudentProgress {
    std::vector<int> algebraGrades;
    std::vector<int> geometryGrades;
    std::vector<int> informaticsGrades;

    // Метод для обчислення середнього балу з конкретного предмета
    double getAverage(const std::vector<int>& grades) const {
        if (grades.empty()) return 0.0;
        double sum = 0;
        for (int g : grades) sum += g;
        return sum / grades.size();
    }
};

// Функція для запису одного рядка тексту в бінарний потік
void writeStringBinary(std::ofstream& out, const std::string& str) {
    size_t length = str.size();
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(str.c_str(), length);
}

// Функція для читання одного рядка тексту з бінарного потоку
std::string readStringBinary(std::ifstream& in) {
    size_t length = 0;
    in.read(reinterpret_cast<char*>(&length), sizeof(length));
    if (in.gcount() == 0) return ""; // Кінець файлу
    
    std::string str(length, '\0');
    in.read(&str[0], length);
    return str;
}

// Функція для генерації тестового бінарного файлу (щоб було що читати в main)
void createTestBinaryFile(const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open()) return;

    // Набір тестових даних
    std::vector<GradeRecord> records = {
        {"Шевченко", "Т.Г.", 10, "Алгебра", 11},
        {"Коваленко", "О.В.", 11, "Геометрія", 10},
        {"Шевченко", "Т.Г.", 10, "Інформатика", 12},
        {"Петренко", "І.І.", 9, "Алгебра", 8},
        {"Шevchenko", "Т.Г.", 10, "Алгебра", 9}, // ще одна оцінка тому ж учню
        {"Коваленко", "О.В.", 11, "Алгебра", 12},
        {"Петренко", "І.І.", 9, "Геометрія", 7}
    };

    for (const auto& rec : records) {
        writeStringBinary(out, rec.lastName);
        writeStringBinary(out, rec.initials);
        out.write(reinterpret_cast<const char*>(&rec.studentClass), sizeof(rec.studentClass));
        writeStringBinary(out, rec.subject);
        out.write(reinterpret_cast<const char*>(&rec.grade), sizeof(rec.grade));
    }
    out.close();
}

int main() {
    // Встановлюємо українську локалізацію
    std::setlocale(LC_ALL, "Ukrainian");

    std::string filename = "grades.dat";

    // 1. Створюємо тестовий файл із даними
    createTestBinaryFile(filename);

    // 2. Читаємо файл та обробляємо результати
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Не вдалося відкрити бінарний файл для читання!\n";
        return 1;
    }

    // Ключ карти: пара <Прізвище, Ініціали>. 
    // std::map автоматично сортує ключі за алфавітом (спочатку за прізвищем, потім за ініціалами)
    std::map<std::pair<std::string, std::string>, StudentProgress> schoolBook;

    while (true) {
        std::string lastName = readStringBinary(in);
        if (lastName.empty()) break; // Якщо не прочиталось прізвище — кінець файлу

        std::string initials = readStringBinary(in);
        
        int studentClass = 0;
        in.read(reinterpret_cast<char*>(&studentClass), sizeof(studentClass));

        std::string subject = readStringBinary(in);

        int grade = 0;
        in.read(reinterpret_cast<char*>(&grade), sizeof(grade));

        // Додаємо оцінку у відповідний вектор нашого учня
        auto& progress = schoolBook[{lastName, initials}];
        if (subject == "Алгебра") {
            progress.algebraGrades.push_back(grade);
        } else if (subject == "Геометрія") {
            progress.geometryGrades.push_back(grade);
        } else if (subject == "Інформатика") {
            progress.informaticsGrades.push_back(grade);
        }
    }
    in.close();

    // 3. Виведення результатів
    std::cout << std::left << std::setw(20) << "Прізвище" 
              << std::setw(10) << "Ініціали" 
              << std::setw(12) << "Алгебра" 
              << std::setw(12) << "Геометрія" 
              << std::setw(12) << "Інформатика" << "\n";
    std::cout << std::string(66, '-') << "\n";

    // Налаштовуємо виведення чисел із рухомою комою (2 знаки після крапки)
    std::cout << std::fixed << std::setprecision(2);

    for (const auto& [namePair, progress] : schoolBook) {
        std::cout << std::left << std::setw(20) << namePair.first 
                  << std::setw(10) << namePair.second
                  << std::setw(12) << progress.getAverage(progress.algebraGrades)
                  << std::setw(12) << progress.getAverage(progress.geometryGrades)
                  << std::setw(12) << progress.getAverage(progress.informaticsGrades) << "\n";
    }

    return 0;
}
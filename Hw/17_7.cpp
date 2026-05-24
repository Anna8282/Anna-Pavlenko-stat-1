#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

// Клас для роботи з текстовими файлами чисел
class FileNumberProcessor {
private:
    std::string filename;
    int numberCount;
    int rowCount;

    // Допоміжний метод для підрахунку чисел та рядків у файлі, а також валідації даних
    void updateStats() {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не вдалося відкрити файл для читання (" + filename + ")");
        }

        numberCount = 0;
        rowCount = 0;
        std::string line;

        while (std::getline(file, line)) {
            rowCount++;
            std::stringstream ss(line);
            std::string token;
            while (ss >> token) {
                // Валідація: чи є токен дійсним числом
                size_t idx;
                try {
                    std::stod(token, &idx);
                    if (idx != token.length()) {
                        throw std::invalid_argument("Знайдено недійсне число: " + token);
                    }
                } catch (...) {
                    throw std::invalid_argument("Файл містить некоректні дані (не дійсне число): " + token);
                }
                numberCount++;
            }
        }
        file.close();
    }

    // Допоміжний метод для зчитування всього файлу в матрицю
    std::vector<std::vector<double>> readToMatrix() {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Помилка читання файлу: " + filename);
        }

        std::vector<std::vector<double>> matrix;
        std::string line;
        while (std::getline(file, line)) {
            std::vector<double> row;
            std::stringstream ss(line);
            double val;
            while (ss >> val) {
                row.push_back(val);
            }
            matrix.push_back(row);
        }
        file.close();
        return matrix;
    }

    // Допоміжний метод для запису матриці назад у файл
    void writeFromMatrix(const std::vector<std::vector<double>>& matrix) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Помилка запису у файл: " + filename);
        }

        for (const auto& row : matrix) {
            for (size_t i = 0; i < row.size(); ++i) {
                file << row[i] << (i + 1 == row.size() ? "" : " ");
            }
            file << "\n";
        }
        file.close();
        updateStats();
    }

public:
    // Конструктор
    FileNumberProcessor(std::string fname) : filename(fname), numberCount(0), rowCount(0) {
        // Спробуємо оновити статистику, якщо файл уже існує
        std::ifstream f(filename);
        if (f.good()) {
            f.close();
            updateStats();
        }
    }

    // Геттери
    int getNumberCount() const { return numberCount; }
    int getRowCount() const { return rowCount; }

    // 1. Введення чисел з консолі в файл рядок за рядком
    void readFromConsole(int linesToInput) {
        std::ofstream file(filename, std::ios::trunc); // Перезапис файлу
        if (!file.is_open()) {
            throw std::runtime_error("Не вдалося створити або відкрити файл: " + filename);
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очищення буфера
        std::cout << "Введіть " << linesToInput << " рядків чисел (розділяйте числа пробілами):\n";
        
        for (int i = 0; i < linesToInput; ++i) {
            std::string line;
            std::cout << "Рядок " << i + 1 << ": ";
            std::getline(std::cin, line);
            file << line << "\n";
        }
        file.close();
        updateStats(); // Перевірка валідності введеного
    }

    // 2. Створення файлу з двовимірного масиву чисел
    void createFromMatrix(const std::vector<std::vector<double>>& matrix) {
        if (matrix.empty()) {
            throw std::invalid_argument("Передано порожній масив чисел.");
        }
        writeFromMatrix(matrix);
    }

    // 3. Виведення змісту файлу на консоль та повернення числа за його абсолютним порядковим номером
    double printAndGetByIndex(int targetIndex) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Помилка читання файлу: " + filename);
        }

        std::cout << "\n--- Вміст файлу '" << filename << "' ---\n";
        std::string line;
        int currentIdx = 0;
        double foundValue = 0;
        bool isFound = false;

        while (std::getline(file, line)) {
            std::cout << line << "\n";
            std::stringstream ss(line);
            double val;
            while (ss >> val) {
                if (currentIdx == targetIndex) {
                    foundValue = val;
                    isFound = true;
                }
                currentIdx++;
            }
        }
        std::cout << "------------------------------------\n";
        file.close();

        if (!isFound) {
            throw std::out_of_range("Некоректний індекс числа. Загальна кількість чисел: " + std::to_string(numberCount));
        }

        return foundValue;
    }

    // 4. Додавання до файлу масиву чисел в кінець новим рядком
    void appendRow(const std::vector<double>& newRow) {
        if (newRow.empty()) return;
        
        std::ofstream file(filename, std::ios::app); // Режим додавання в кінець
        if (!file.is_open()) {
            throw std::runtime_error("Помилка відкриття файлу для додавання: " + filename);
        }

        for (size_t i = 0; i < newRow.size(); ++i) {
            file << newRow[i] << (i + 1 == newRow.size() ? "" : " ");
        }
        file << "\n";
        file.close();
        updateStats();
    }

    // 5. Видалення числа за даним номером рядку та місцем в ньому (індексація з 0)
    void deleteNumberAt(int rowIdx, int colIdx) {
        auto matrix = readToMatrix();

        if (rowIdx < 0 || rowIdx >= static_cast<int>(matrix.size())) {
            throw std::out_of_range("Некоректний номер рядка.");
        }
        if (colIdx < 0 || colIdx >= static_cast<int>(matrix[rowIdx].size())) {
            throw std::out_of_range("Некоректне місце числа в рядку.");
        }

        // Видаляємо елемент з конкретного рядка
        matrix[rowIdx].erase(matrix[rowIdx].begin() + colIdx);

        // Якщо рядок став порожнім, можна його видалити за бажанням, але залишимо порожнім або видалимо:
        if (matrix[rowIdx].empty()) {
            matrix.erase(matrix.begin() + rowIdx);
        }

        writeFromMatrix(matrix);
    }
};

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    try {
        FileNumberProcessor processor("data.txt");

        // 1. Тест введення з консолі
        processor.readFromConsole(2); 
        std::cout << "Статистика: чисел - " << processor.getNumberCount() 
                  << ", рядків - " << processor.getRowCount() << "\n";

        // 2. Тест виведення та отримання за індексом
        int searchIdx = 2;
        double val = processor.printAndGetByIndex(searchIdx);
        std::cout << "Число за абсолютним індексом " << searchIdx << " дорівнює: " << val << "\n";

        // 3. Тест додавання нового рядка
        std::cout << "\nДодаємо новий рядок чисел [10.5, 11.2, 12.8]...\n";
        processor.appendRow({10.5, 11.2, 12.8});
        
        // 4. Тест видалення елемента (наприклад, з рядка 0, позиція 1)
        std::cout << "\nВидаляємо число з рядка 0, позиція 1...\n";
        processor.deleteNumberAt(0, 1);

        // Виведемо фінальний результат
        processor.printAndGetByIndex(0);
        std::cout << "Фінальна статистика: чисел - " << processor.getNumberCount() 
                  << ", рядків - " << processor.getRowCount() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "\n[ПЕРЕХОПЛЕНО ВИКЛЮЧЕННЯ]: " << e.what() << "\n";
    }

    return 0;
}
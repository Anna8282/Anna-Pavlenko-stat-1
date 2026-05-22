#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <random>   // Для генерації випадкових даних
#include <chrono>   // Для ініціалізації генератора часом
#include "ArrayStatistic.h"
#include "tests.h"

// Функція для розрахунку коефіцієнта рангової кореляції Спірмена
double calculateSpearman(const std::vector<double>& ranks1, const std::vector<double>& ranks2) {
    size_t n = ranks1.size();
    if (n < 2) return 0;
    double sum_d_sq = 0;
    for (size_t i = 0; i < n; ++i) {
        double d = ranks1[i] - ranks2[i];
        sum_d_sq += d * d;
    }
    return 1.0 - (6.0 * sum_d_sq) / (n * (n * n - 1.0));
}

// Критерій Вілкоксона (Манна-Вітні) для незалежних вибірок
double calculateWilcoxonW(const std::vector<double>& vec1, const std::vector<double>& vec2, const ArrayStatistic& stat) {
    std::vector<double> combined = vec1;
    combined.insert(combined.end(), vec2.begin(), vec2.end());
    std::vector<double> all_ranks = stat.calculateRanks(combined);

    double rank_sum1 = 0;
    for (size_t i = 0; i < vec1.size(); ++i) {
        rank_sum1 += all_ranks[i];
    }
    return rank_sum1;
}

// Функція обробки даних та запису розлогого аналізу у файл
void runStatisticalAnalysis(const ArrayStatistic& stat, const std::string& output_filename) {
    std::ofstream output_file(output_filename);
    const auto& datasets = stat.getData();
    
    output_file << "==================================================================\n";
    output_file << "         ЗВІТ З ПЕРЕВІРКИ СТАТИСТИЧНИХ ГІПОТЕЗ ТА КОЕФІЦІЄНТІВ    \n";
    output_file << "==================================================================\n\n";

    if (datasets.size() < 2) {
        output_file << "Помилка: Для порівняння пар масивів потрібно мінімум 2 рядки даних.\n";
        output_file.close();
        return;
    }

    const auto& X = datasets[0];
    const auto& Y = datasets[1];
    size_t n1 = X.size();
    size_t n2 = Y.size();

    double meanX = stat.getMean(X);
    double meanY = stat.getMean(Y);
    double varX = stat.getVariance(X, meanX);
    double varY = stat.getVariance(Y, meanY);

    output_file << "ПАРАМЕТРИ ВИБІРОК:\n";
    output_file << "  Масив X: N = " << n1 << ", Середнє = " << meanX << ", Дисперсія = " << varX << "\n";
    output_file << "  Масив Y: N = " << n2 << ", Середнє = " << meanY << ", Дисперсія = " << varY << "\n\n";

    // 1. КОЕФІЦІЄНТ КОРЕЛЯЦІЇ СПІРМЕНА
    output_file << "1. КОЕФІЦІЄНТ КОРЕЛЯЦІЇ СПІРМЕНА:\n";
    if (n1 == n2) {
        std::vector<double> ranksX = stat.calculateRanks(X);
        std::vector<double> ranksY = stat.calculateRanks(Y);
        double rho = calculateSpearman(ranksX, ranksY);
        output_file << "   - Коефіцієнт Спірмена (rho): " << std::fixed << std::setprecision(4) << rho << "\n";
        output_file << "   - H0: Зв'язок між масивами відсутній (rho = 0).\n";
        if (n1 > 2 && std::abs(rho) < 1.0) {
            double t_rho = rho * std::sqrt((n1 - 2.0) / (1.0 - rho * rho));
            output_file << "   - t-критерій для Спірмена: " << t_rho << " (df = " << n1 - 2 << ")\n";
        }
    } else {
        output_file << "   - [Неможливо порахувати]: Масиви мають різну довжину.\n";
    }
    output_file << "\n";

    // 2. КРИТЕРІЙ ФІШЕРА-СНЕДЕКОРА
    output_file << "2. КРИТЕРІЙ ФІШЕРА-СНЕДЕКОРА (Рівність дисперсій):\n";
    output_file << "   - H0: Дисперсії рівні.\n";
    if (varX > 0 && varY > 0) {
        double F = (varX >= varY) ? (varX / varY) : (varY / varX);
        size_t df_num = (varX >= varY) ? (n1 - 1) : (n2 - 1);
        size_t df_denom = (varX >= varY) ? (n2 - 1) : (n1 - 1);
        output_file << "   - Емпіричне значення F-критерію: " << F << "\n";
        double F_crit = 2.5 + 2.0 / df_num + 2.0 / df_denom; 
        output_file << "   - Критичне значення F-табличне (орієнтовно): ~" << F_crit << "\n";
        output_file << "   - Висновок: " << (F > F_crit ? "H0 ВІДХИЛЯЄТЬСЯ (дисперсії не рівні)" : "H0 ПРИЙМАЄТЬСЯ (дисперсії рівні)") << "\n";
    } else {
        output_file << "   - [Помилка]: Одна з дисперсій дорівнює 0.\n";
    }
    output_file << "\n";

    // 3. t-КРИТЕРІЙ СТЬЮДЕНТА
    output_file << "3. t-КРИТЕРІЙ СТЬЮДЕНТА (Малі незалежні вибірки, N <= 30):\n";
    output_file << "   - H0: Середні значення рівні.\n";
    if (n1 >= 2 && n2 >= 2) {
        double pooled_var = ((n1 - 1) * varX + (n2 - 1) * varY) / (n1 + n2 - 2);
        if (pooled_var > 0) {
            double t_student = (meanX - meanY) / std::sqrt(pooled_var * (1.0 / n1 + 1.0 / n2));
            output_file << "   - Емпіричне значення t-Стьюдента: " << std::abs(t_student) << "\n";
            double t_crit_small = 2.0 + 4.0 / (n1 + n2 - 2);
            output_file << "   - Критичне значення t-табличне: ~" << t_crit_small << "\n";
            output_file << "   - Висновок: " << (std::abs(t_student) > t_crit_small ? "H0 ВІДХИЛЯЄТЬСЯ (середні не рівні)" : "H0 ПРИЙМАЄТЬСЯ (середні рівні)") << "\n";
        }
    } else {
        output_file << "   - Недостатньо даних.\n";
    }
    output_file << "\n";

    // 4. Z-КРИТЕРІЙ
    output_file << "4. Z-КРИТЕРІЙ (Великі незалежні вибірки, N > 30):\n";
    output_file << "   - H0: Середні значення рівні.\n";
    if (varX > 0 && varY > 0) {
        double Z = (meanX - meanY) / std::sqrt(varX / n1 + varY / n2);
        output_file << "   - Розраховане значення Z-статистики: " << std::abs(Z) << "\n";
        output_file << "   - Критичне значення Z (alpha=0.05): 1.9600\n";
        output_file << "   - Висновок: " << (std::abs(Z) > 1.96 ? "H0 ВІДХИЛЯЄТЬСЯ (середні не рівні)" : "H0 ПРИЙМАЄТЬСЯ (середні рівні)") << "\n";
    }
    output_file << "\n";

    // 5. КРИТЕРІЙ ВІЛКОКСОНА-МАННА-ВІТНІ
    output_file << "5. РАНГОВИЙ КРИТЕРІЙ ВІЛКОКСОНА-МАННА-ВІТНІ:\n";
    output_file << "   - H0: Розподіли масивів ідентичні (немає зсуву середніх).\n";
    double W1 = calculateWilcoxonW(X, Y, stat);
    double U1 = W1 - (n1 * (n1 + 1.0)) / 2.0;
    double U2 = n1 * n2 - U1;
    double U_stat = std::min(U1, U2);
    
    output_file << "   - Статистика U (Манна-Вітні): " << U_stat << "\n";
    double meanU = (n1 * n2) / 2.0;
    double stdU = std::sqrt((n1 * n2 * (n1 + n2 + 1.0)) / 12.0);
    if (stdU > 0) {
        double Z_u = (U_stat - meanU) / stdU;
        output_file << "   - Z-оцінка для критерію: " << std::abs(Z_u) << "\n";
        output_file << "   - Висновок: " << (std::abs(Z_u) > 1.96 ? "H0 ВІДХИЛЯЄТЬСЯ (розподіли мають зсув)" : "H0 ПРИЙМАЄТЬСЯ (розподіли однакові)") << "\n";
    }

    output_file << "==================================================================\n";
    output_file.close();
}

int main(int argc, char* argv[]) {
    // Налаштування консолі на роботу з UTF-8 для коректного введення/виведення українською
#if defined(_WIN32) || defined(_WIN64)
    system("chcp 65001 > nul");
#endif

    if (argc > 1 && std::strcmp(argv[1], "--test") == 0) {
        runAllTests();
        return 0;
    }

    std::cout << "=== СИСТЕМА СТАТИСТИЧНОГО ТЕСТУВАННЯ МАСИВІВ ===\n\n";
    std::cout << "Оберіть режим роботи програми:\n";
    std::cout << "  1 - Читання фіксованих даних з файлу input.txt\n";
    std::cout << "  2 - Згенерувати випадкові тест-масиви (Стрес-тест)\n";
    std::cout << "Ваш вибір (1 або 2): ";
    
    int mode;
    std::cin >> mode;

    ArrayStatistic stat;

    if (mode == 2) {
        size_t test_size;
        std::cout << "\nВведіть бажану кількість елементів для тестування (наприклад, 15 або 40): ";
        std::cin >> test_size;

        if (test_size < 2) {
            std::cout << "Помилка: Кількість елементів має бути не менше 2!\n";
            return 1;
        }

        // Налаштування генератора випадкових чисел
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator(seed);
        std::uniform_real_distribution<double> distribution(10.0, 90.0); // числа від 10 до 90

        // Генеруємо масив X (рядок 0)
        std::vector<double> mock_X;
        for (size_t i = 0; i < test_size; ++i) {
            stat.addElement(0, distribution(generator));
            mock_X.push_back(stat.getData()[0].back());
        }

        // Генеруємо масив Y (рядок 1)
        for (size_t i = 0; i < test_size; ++i) {
            stat.addElement(1, distribution(generator));
        }

        // Додатково перезапишемо згенеровані випадкові дані в інпут файл, 
        // щоб викладач бачив, ЯКІ саме числа програма придумала.
        std::ofstream generated_input("input.txt");
        for (double val : stat.getData()[0]) generated_input << val << " ";
        generated_input << "\n";
        for (double val : stat.getData()[1]) generated_input << val << " ";
        generated_input << "\n";
        generated_input.close();

        std::cout << "\n[Успішно]: Випадкові масиви розміром " << test_size << " згенеровано та записано в input.txt!\n";

    } else {
        // Стандартний режим читання наявного файлу
        std::ifstream input_file("input.txt");
        if (!input_file.is_open()) {
            std::cerr << "Помилка: не вдалося відкрити input.txt! Спочатку створіть його або оберіть режим 2.\n";
            return 1;
        }

        std::string line;
        size_t row = 0;
        while (std::getline(input_file, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            double val;
            while (ss >> val) {
                stat.addElement(row, val);
            }
            row++;
        }
        input_file.close();
        std::cout << "\n[Успішно]: Дані зчитано з наявного файлу input.txt\n";
    }

    // Запуск розрахунків та формування розлогого звіту
    runStatisticalAnalysis(stat, "output.txt");
    std::cout << "[Готово]: Комплексну перевірку гіпотез завершено. Звіт збережено в output.txt\n";

    return 0;
}
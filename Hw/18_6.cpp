#include <iostream>
#include <string>
#include <utility>
#include <stdexcept>
#include <cmath>

// --- ОСНОВНИЙ ШАБЛОН КЛАСУ ДЛЯ ЧИСЛОВИХ ТИПІВ ---
template <typename T>
class Rational {
private:
    std::pair<T, T> fraction; // first - чисельник, second - знаменник

    void simplify() {
        if (fraction.second == 0) {
            throw std::runtime_error("Знаменник не може дорівнювати нулю.");
        }
        // Найпростіше скорочення для цілих типів
        T a = std::abs(fraction.first);
        T b = std::abs(fraction.second);
        while (b != 0) {
            a %= b;
            std::swap(a, b);
        }
        if (a != 0) {
            fraction.first /= a;
            fraction.second /= a;
        }
        if (fraction.second < 0) {
            fraction.first = -fraction.first;
            fraction.second = -fraction.second;
        }
    }

public:
    // Конструктори
    Rational() : fraction(0, 1) {}
    Rational(T num, T den) : fraction(num, den) {
        simplify();
    }

    // Геттери
    T getNum() const { return fraction.first; }
    T getDen() const { return fraction.second; }

    // Арифметичні операції
    Rational operator+(const Rational& other) const {
        return Rational(fraction.first * other.fraction.second + other.fraction.first * fraction.second,
                        fraction.second * other.fraction.second);
    }

    Rational operator-(const Rational& other) const {
        return Rational(fraction.first * other.fraction.second - other.fraction.first * fraction.second,
                        fraction.second * other.fraction.second);
    }

    Rational operator*(const Rational& other) const {
        return Rational(fraction.first * other.fraction.first, fraction.second * other.fraction.second);
    }

    Rational operator/(const Rational& other) const {
        return Rational(fraction.first * other.fraction.second, fraction.second * other.fraction.first);
    }

    // Остача від ділення за умовою: "ділення після якого видаляється ціла частина"
    // Тобто: a/b % c/d = (a/b) - floor((a/b)/(c/d)) * (c/d)
    Rational operator%(const Rational& other) const {
        double val1 = static_cast<double>(fraction.first) / fraction.second;
        double val2 = static_cast<double>(other.fraction.first) / other.fraction.second;
        if (val2 == 0) throw std::runtime_error("Ділення на нуль при обчисленні остачі.");
        
        double integer_part;
        std::modf(val1 / val2, &integer_part); // отримуємо цілу частину від ділення дробу на дріб
        
        Rational temp(other.fraction.first * static_cast<T>(integer_part), other.fraction.second);
        return *this - temp;
    }

    // Оператори порівняння
    bool operator==(const Rational& other) const {
        return fraction.first * other.fraction.second == other.fraction.first * fraction.second;
    }

    bool operator<(const Rational& other) const {
        return fraction.first * other.fraction.second < other.fraction.first * fraction.second;
    }

    bool operator>(const Rational& other) const { return other < *this; }
    bool operator<=(const Rational& other) const { return !(*this > other); }
    bool operator>=(const Rational& other) const { return !(*this < other); }

    // Введення/виведення
    void print() const {
        std::cout << fraction.first << "/" << fraction.second;
    }

    void read() {
        std::cout << "Введіть чисельник та знаменник: ";
        std::cin >> fraction.first >> fraction.second;
        simplify();
    }
};


// --- ПОВНА СПЕЦІАЛІЗАЦІЯ ШАБЛОНУ ДЛЯ РЯДКІВ (std::string) ---
template <>
class Rational<std::string> {
private:
    std::pair<std::string, std::string> fraction;

public:
    Rational() : fraction("0", "1") {}
    Rational(std::string num, std::string den) : fraction(num, den) {}

    // Додавання для рядків за умовою — це конкатенація
    Rational operator+(const Rational& other) const {
        return Rational(fraction.first + other.fraction.first, fraction.second + other.fraction.second);
    }

    // Усі інші арифметичні операції мають викидати винятки
    Rational operator-(const Rational&) const { throw std::runtime_error("Операція віднімання заборонена для рядків!"); }
    Rational operator*(const Rational&) const { throw std::runtime_error("Операція множення заборонена для рядків!"); }
    Rational operator/(const Rational&) const { throw std::runtime_error("Операція ділення заборонена для рядків!"); }
    Rational operator%(const Rational&) const { throw std::runtime_error("Операція взяття остачі заборонена для рядків!"); }

    // Порівняння (лексикографічне для рядків)
    bool operator==(const Rational& other) const {
        return fraction.first == other.fraction.first && fraction.second == other.fraction.second;
    }
    bool operator<(const Rational& other) const {
        return (fraction.first + "/" + fraction.second) < (other.fraction.first + "/" + other.fraction.second);
    }
    bool operator>(const Rational& other) const { return other < *this; }

    // Виведення у вигляді "чисельник / знаменник"
    void print() const {
        std::cout << "\"" << fraction.first << " / " << fraction.second << "\"";
    }

    void read() {
        std::cout << "Введіть чисельник (рядок) та знаменник (рядок): ";
        std::cin >> fraction.first >> fraction.second;
    }
};


int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    // --- Тест 1: Числові раціональні числа (int) ---
    std::cout << "=== ТЕСТ ДЛЯ ЧИСЛОВИХ ТИПІВ (int) ===\n";
    try {
        Rational<int> r1(1, 2); // 1/2
        Rational<int> r2(1, 3); // 1/3

        std::cout << "r1 = "; r1.print(); std::cout << "\n";
        std::cout << "r2 = "; r2.print(); std::cout << "\n";

        Rational<int> sum = r1 + r2;
        std::cout << "Сума: "; sum.print(); std::cout << "\n";

        Rational<int> rem = r1 % r2; 
        std::cout << "Остача (1/2 % 1/3): "; rem.print(); std::cout << "\n";

        std::cout << "Чи r1 > r2? " << (r1 > r2 ? "Так" : "Ні") << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Помилка: " << e.what() << "\n";
    }

    // --- Тест 2: Спеціалізація для рядків (std::string) ---
    std::cout << "\n=== ТЕСТ ДЛЯ РЯДКОВОЇ СПЕЦІАЛІЗАЦІЇ ===\n";
    try {
        Rational<std::string> s1("Top", "Dev");
        Rational<std::string> s2("Code", "Repo");

        std::cout << "s1 = "; s1.print(); std::cout << "\n";
        std::cout << "s2 = "; s2.print(); std::cout << "\n";

        // Додавання (конкатенація)
        Rational<std::string> s_sum = s1 + s2;
        std::cout << "Результат конкатенації (+): "; s_sum.print(); std::cout << "\n";

        // Перевірка порівняння
        std::cout << "Чи s1 == s2? " << (s1 == s2 ? "Так" : "Ні") << "\n";

        // Спроба викликати заборонену операцію (множення)
        std::cout << "Спроба виконати множення рядків...\n";
        Rational<std::string> s_mul = s1 * s2;

    } catch (const std::exception& e) {
        std::cerr << "[Очікуване виключення]: " << e.what() << "\n";
    }

    return 0;
}
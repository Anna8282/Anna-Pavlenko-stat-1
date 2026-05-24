#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <string>

// Оголошення базового класу, щоб класи-нащадки могли приймати його у методах
class Number {
public:
    virtual ~Number() = default;

    // Чисто віртуальні методи для введення/виведення
    virtual void print() const = 0;
    virtual void read() = 0;

    // Арифметичні операції, що повертають новий об'єкт через розумний покажчик
    virtual std::unique_ptr<Number> add(const Number& other) const = 0;
    virtual std::unique_ptr<Number> multiply(const Number& other) const = 0;
    virtual std::unique_ptr<Number> divide(const Number& other) const = 0;

    // Клонування об'єкта (потрібно для зручного копіювання всередині алгоритмів)
    virtual std::unique_ptr<Number> clone() const = 0;
};

// --- КЛАС РАЦІОНАЛЬНЕ ЧИСЛО ---
class Rational : public Number {
private:
    long long num; // чисельник
    long long den; // знаменник

    // Метод для скорочення дробу
    void simplify() {
        long long a = std::abs(num);
        long long b = std::abs(den);
        while (b) {
            a %= b;
            std::swap(a, b);
        }
        num /= a;
        den /= a;
        if (den < 0) {
            num = -num;
            den = -den;
        }
    }

public:
    Rational(long long n = 0, long long d = 1) : num(n), den(d) {
        if (den == 0) den = 1; // Захист від ділення на нуль
        simplify();
    }

    void print() const override {
        if (den == 1) std::cout << num;
        else std::cout << num << "/" << den;
    }

    void read() override {
        std::cout << "Введіть чисельник і знаменник: ";
        std::cin >> num >> den;
        if (den == 0) {
            std::cout << "Знаменник не може бути 0. Встановлено 1.\n";
            den = 1;
        }
        simplify();
    }

    std::unique_ptr<Number> clone() const override {
        return std::make_unique<Rational>(num, den);
    }

    std::unique_ptr<Number> add(const Number& other) const override {
        const auto& o = dynamic_cast<const Rational&>(other);
        return std::make_unique<Rational>(num * o.den + o.num * den, den * o.den);
    }

    std::unique_ptr<Number> multiply(const Number& other) const override {
        const auto& o = dynamic_cast<const Rational&>(other);
        return std::make_unique<Rational>(num * o.num, den * o.den);
    }

    std::unique_ptr<Number> divide(const Number& other) const override {
        const auto& o = dynamic_cast<const Rational&>(other);
        return std::make_unique<Rational>(num * o.den, den * o.num);
    }
};

// --- КЛАС КОМПЛЕКСНЕ ЧИСЛО ---
class Complex : public Number {
private:
    double re; // дійсна частина
    double im; // уявна частина

public:
    Complex(double r = 0.0, double i = 0.0) : re(r), im(i) {}

    void print() const override {
        if (im >= 0) std::cout << re << " + " << im << "i";
        else std::cout << re << " - " << std::abs(im) << "i";
    }

    void read() override {
        std::cout << "Введіть дійсну та уявну частини (Re Im): ";
        std::cin >> re >> im;
    }

    std::unique_ptr<Number> clone() const override {
        return std::make_unique<Complex>(re, im);
    }

    std::unique_ptr<Number> add(const Number& other) const override {
        const auto& o = dynamic_cast<const Complex&>(other);
        return std::make_unique<Complex>(re + o.re, im + o.im);
    }

    std::unique_ptr<Number> multiply(const Number& other) const override {
        const auto& o = dynamic_cast<const Complex&>(other);
        return std::make_unique<Complex>(re * o.re - im * o.im, re * o.im + im * o.re);
    }

    std::unique_ptr<Number> divide(const Number& other) const override {
        const auto& o = dynamic_cast<const Complex&>(other);
        double denom = o.re * o.re + o.im * o.im;
        if (denom == 0) return std::make_unique<Complex>(0, 0);
        return std::make_unique<Complex>((re * o.re + im * o.im) / denom, (im * o.re - re * o.im) / denom);
    }
};

// --- ФУНКЦІЇ ДЛЯ РОБОТИ З ПОЛІНОМОМ ---

// Введення поліному: повертає вектор коефіцієнтів (від старшого степеня до вільного члена або навпаки)
// Тут реалізовано від вільного члена a0 + a1*x + a2*x^2 + ... + an*x^n
std::vector<std::unique_ptr<Number>> inputPolynomial(int degree, const Number& prototype) {
    std::vector<std::unique_ptr<Number>> coefficients;
    std::cout << "\nВведення коефіцієнтів поліному степеня " << degree << ":\n";
    for (int i = 0; i <= degree; ++i) {
        std::cout << "Коефіцієнт біля x^" << i << " -> ";
        auto coef = prototype.clone();
        coef->read();
        coefficients.push_back(std::move(coef));
    }
    return coefficients;
}

// Обчислення значення за схемою Горнера (або послідовним додаванням)
// Оскільки використовуємо класи, ідемо з кінця: P(x) = a0 + x*(a1 + x*(a2 + ...))
std::unique_ptr<Number> evaluatePolynomial(const std::vector<std::unique_ptr<Number>>& coeffs, const Number& x) {
    if (coeffs.empty()) return nullptr;
    
    // Починаємо зі старшого коефіцієнта
    auto result = coeffs.back()->clone();
    
    for (int i = static_cast<int>(coeffs.size()) - 2; i >= 0; --i) {
        auto multiplied = result->multiply(x);
        result = multiplied->add(*coeffs[i]);
    }
    return result;
}

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    int choice;
    std::cout << "Виберіть тип чисел для поліному:\n1. Раціональні числа (дроби)\n2. Комплексні числа\nВаш вибір: ";
    std::cin >> choice;

    int degree;
    std::cout << "Введіть степінь поліному: ";
    std::cin >> degree;

    if (choice == 1) {
        Rational prototype;
        auto coeffs = inputPolynomial(degree, prototype);

        std::cout << "\nВведіть точку x, в якій обчислити поліном:\n";
        Rational x;
        x.read();

        auto result = evaluatePolynomial(coeffs, x);

        std::cout << "\nЗначення поліному в точці ";
        x.print();
        std::cout << " дорівнює: ";
        result->print();
        std::cout << "\n";

    } else if (choice == 2) {
        Complex prototype;
        auto coeffs = inputPolynomial(degree, prototype);

        std::cout << "\nВведіть точку x, в якій обчислити поліном:\n";
        Complex x;
        x.read();

        auto result = evaluatePolynomial(coeffs, x);

        std::cout << "\nЗначення поліному в точці (";
        x.print();
        std::cout << ") дорівнює: ";
        result->print();
        std::cout << "\n";
    } else {
        std::cout << "Неправильний вибір.\n";
    }

    return 0;
}
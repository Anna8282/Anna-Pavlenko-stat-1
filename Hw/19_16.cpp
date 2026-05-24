#include <iostream>
#include <vector>
#include <deque>

// Функція для заповнення деку за вказаною логікою
std::deque<int> processVectorToDeque(const std::vector<int>& vec) {
    std::deque<int> D;
    
    int halfSize = static_cast<int>(vec.size()) / 2;

    // 1. Першу половину чисел додаємо в кінець деку, щоб зберегти прямий порядок
    for (int i = 0; i < halfSize; ++i) {
        D.push_back(vec[i]);
    }

    // 2. Другу половину чисел додаємо також в кінець деку, але йдемо з кінця вектора,
    //    щоб отримати зворотний порядок для другої частини
    for (int i = static_cast<int>(vec.size()) - 1; i >= halfSize; --i) {
        D.push_back(vec[i]);
    }

    return D;
}

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    // Створюємо тестовий вектор із парною кількістю елементів
    std::vector<int> currentVector = {1, 2, 3, 4, 10, 20, 30, 40};
    
    std::cout << "Початковий вектор: ";
    for (int num : currentVector) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    // Перевірка на парність кількості елементів
    if (currentVector.size() % 2 != 0) {
        std::cout << "Помилка: Вектор повинен містити парну кількість елементів!\n";
        return 1;
    }

    // Обробка
    std::deque<int> resultDeque = processVectorToDeque(currentVector);

    // Виведення результату
    std::cout << "Отриманий дек D:    ";
    for (int num : resultDeque) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    return 0;
}
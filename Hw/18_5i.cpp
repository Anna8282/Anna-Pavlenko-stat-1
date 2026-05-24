#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// Шаблонний клас Масив
template <typename T>
class Array {
private:
    std::vector<T> data; // внутрішній масив даних довільного типу

public:
    // Конструктор
    Array(const std::vector<T>& initData) : data(initData) {}

    // Геттер для виведення або перевірки розміру
    size_t getSize() const { return data.size(); }

    // Метод для виведення масиву на екран
    void print() const {
        for (const auto& elem : data) {
            std::cout << elem << " ";
        }
        std::cout << "\n";
    }

    // --- СТАТИЧНІ МЕТОДИ СОРТУВАННЯ (Inplace) ---

    // Допоміжний статичний метод для перетворення піддерева на купу (Heapify)
    static void heapify(std::vector<T>& arr, int n, int i) {
        int largest = i;       // Ініціалізуємо найбільший елемент як корінь
        int left = 2 * i + 1;  // Лівий нащадок
        int right = 2 * i + 2; // Правий нащадок

        // Якщо лівий нащадок більший за корінь
        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }

        // Якщо правий нащадок більший, ніж найбільший на даний момент
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }

        // Якщо найбільший елемент не корінь
        if (largest != i) {
            std::swap(arr[i], arr[largest]);

            // Рекурсивно перетворюємо на купу зачеплене піддерево
            heapify(arr, n, largest);
        }
    }

    // Статичний метод сортування купою
    static void heapSortStatic(std::vector<T>& arr) {
        int n = static_cast<int>(arr.size());

        // 1. Будуємо купу (перегрупуємо масив)
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i);
        }

        // 2. Один за одним витягаємо елементи з купи
        for (int i = n - 1; i > 0; i--) {
            // Переміщуємо поточний корінь у кінець
            std::swap(arr[0], arr[i]);

            // Викликаємо heapify на зменшеній купі
            heapify(arr, i, 0);
        }
    }

    // --- МЕТОД ОБ'ЄКТА ДЛЯ СОРТУВАННЯ ВЛАСНОГО МАСИВУ ---
    void sortHeap() {
        // Просто викликаємо наш статичний метод, передаючи туди внутрішній вектор data
        heapSortStatic(this->data);
    }
};

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    // --- Тест 1: Масив цілих чисел (int) ---
    std::cout << "--- Тест з цілими числами ---\n";
    std::vector<int> intVec = {12, 11, 13, 5, 6, 7, -2, 0};
    Array<int> intArray(intVec);

    std::cout << "Початковий масив: ";
    intArray.print();

    // Сортуємо внутрішній масив об'єкта
    intArray.sortHeap();
    std::cout << "Відсортований масив (метод об'єкта): ";
    intArray.print();


    // --- Тест 2: Статичний метод на довільному векторі рядків (std::string) ---
    std::cout << "\n--- Тест зі стрінгами (Статичний метод) ---\n";
    std::vector<std::string> stringVec = {"яблуко", "груша", "апельсин", "слива", "банан"};
    
    std::cout << "Початковий вектор: ";
    for (const auto& s : stringVec) std::cout << s << " ";
    std::cout << "\n";

    // Виклик статичного методу без створення екземпляра класу Array
    Array<std::string>::heapSortStatic(stringVec);

    std::cout << "Відсортований вектор: ";
    for (const auto& s : stringVec) std::cout << s << " ";
    std::cout << "\n";

    return 0;
}
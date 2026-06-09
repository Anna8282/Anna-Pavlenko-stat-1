#include <iostream>
#include <map>
#include <set>
#include <string>

// --- 1. ПЕРЕВАНТАЖЕННЯ ДЛЯ std::set ---
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::set<T>& s) {
    bool first = true;
    for (const auto& elem : s) {
        if (!first) {
            os << ","; // Розділювач між елементами без зайвих пробілів за прикладом (1,3)
        }
        os << elem;
        first = false;
    }
    return os;
}

// --- 2. ПЕРЕВАНТАЖЕННЯ ДЛЯ std::multiset ---
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::multiset<T>& ms) {
    bool first = true;
    for (const auto& elem : ms) {
        if (!first) {
            os << ",";
        }
        os << elem;
        first = false;
    }
    return os;
}

// --- 3. ПЕРЕВАНТАЖЕННЯ ДЛЯ std::map ---
template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m) {
    bool first = true;
    for (const auto& pair : m) {
        if (!first) {
            os << "; "; // Розділювач між парами за прикладом (1=123; 2=456)
        }
        os << pair.first << "=" << pair.second;
        first = false;
    }
    return os;
}

// --- 4. ПЕРЕВАНТАЖЕННЯ ДЛЯ std::multimap ---
template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::multimap<K, V>& mm) {
    bool first = true;
    for (const auto& pair : mm) {
        if (!first) {
            os << "; ";
        }
        os << pair.first << "=" << pair.second;
        first = false;
    }
    return os;
}

int main() {
    // Налаштування виведення для коректного відображення, якщо знадобляться інші типи
    std::setlocale(LC_ALL, "Ukrainian");

    // --- Відтворення прикладу з умови завдання ---
    std::set<int> testSet{1, 3};
    std::map<int, std::string> testMap;
    testMap[1] = "123";
    testMap[2] = "456";

    // Виведення через стандартний cout <<
    std::cout << testMap << "\n";
    std::cout << testSet << "\n";


    // --- Додатковий тест для multimap та multiset (для повноти лабораторної) ---
    std::cout << "\n--- Додатковий тест для multi-контейнерів ---\n";
    
    std::multiset<double> testMultiSet{1.5, 1.5, 3.14};
    std::cout << testMultiSet << "\n";

    std::multimap<std::string, int> testMultiMap;
    testMultiMap.insert({"A", 10});
    testMultiMap.insert({"A", 20});
    testMultiMap.insert({"B", 30});
    std::cout << testMultiMap << "\n";

    return 0;
}
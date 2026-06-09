#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <cctype>
#include <set>

// 1. Перерахування для погоди (використовуємо enum class для безпеки типів)
enum class Weather {
    RAINY,   // ДОЩИТЬ
    SNOWY,   // СНІЖНО
    CLOUDY,  // ХМАРНО
    CLEAR    // ЯСНО
};

// Допоміжна функція для отримання текстового представлення погоди
std::string weatherToString(Weather w) {
    switch (w) {
        case Weather::RAINY:  return "ДОЩИТЬ";
        case Weather::SNOWY:  return "СНІЖНО";
        case Weather::CLOUDY: return "ХМАРНО";
        case Weather::CLEAR:  return "ЯСНО";
        default:              return "НЕВІДОМО";
    }
}

// 2. Клас Місто
class Town {
private:
    std::string name;   // Назва міста (в нижньому регістрі)
    int population;     // Населення [100, 1000000)
    double height;      // Висота [0, 8000) футів
    Weather weather;    // Погода

public:
    // Конструктор
    Town(std::string name, int population, double height, Weather weather)
        : name(name), population(population), height(height), weather(weather) {
        // Про всяк випадок примусово переводимо назву в нижній регістр
        std::transform(this->name.begin(), this->name.end(), this->name.begin(), 
                       [](unsigned char c) { return std::tolower(c); });
    }

    // Геттери
    std::string getName() const { return name; }
    int getPopulation() const { return population; }
    double getHeight() const { return height; }
    Weather getWeather() const { return weather; }

    // Метод для збереження даних у рядок текстового файлу
    void writeToFile(std::ofstream& out) const {
        if (out.is_open()) {
            out << name << " " 
                << population << " " 
                << height << " " 
                << weatherToString(weather) << "\n";
        }
    }
};

// 3. Клас-Генератор об'єктів Town
class TownGenerator {
private:
    std::mt19937 rng; // Сучасний генератор випадкових чисел (Вихр Мерсенна)
    std::set<std::string> generatedNames; // Для контролю унікальності назв міст

    // Допоміжний метод для генерації випадкової унікальної назви міста в нижньому регістрі
    std::string generateUniqueName() {
        std::uniform_int_distribution<int> lenDist(4, 8); // Довжина назви від 4 до 8 літер
        std::uniform_int_distribution<int> charDist('a', 'z'); // Тільки маленькі англійські літери
        
        std::string newName;
        do {
            newName.clear();
            int length = lenDist(rng);
            for (int i = 0; i < length; ++i) {
                newName += static_cast<char>(charDist(rng));
            }
        } while (generatedNames.count(newName) > 0); // Повторюємо, якщо така назва вже є

        generatedNames.insert(newName);
        return newName;
    }

public:
    // Конструктор генератора (ініціалізуємо зерно випадковості)
    TownGenerator() {
        std::random_device rd;
        rng.seed(rd());
    }

    // Основний метод генерації об'єкта Town
    Town generateTown() {
        std::string name = generateUniqueName();

        // Розподіл для популяції в межах [100, 1000000)
        std::uniform_int_distribution<int> popDist(100, 999999);

        // Розподіл для висоти між [0, 8000) футами
        std::uniform_real_distribution<double> heightDist(0.0, 7999.99);

        // Розподіл для вибору погоди (0 - RAINY, 1 - SNOWY, 2 - CLOUDY, 3 - CLEAR)
        std::uniform_int_distribution<int> weatherDist(0, 3);
        Weather randomWeather = static_cast<Weather>(weatherDist(rng));

        return Town(name, popDist(rng), heightDist(rng), randomWeather);
    }
};

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    const int TOWNS_COUNT = 10; // Кількість міст для генерації
    std::vector<Town> towns;
    TownGenerator generator;

    std::cout << "Генерація об'єктів міст...\n";
    for (int i = 0; i < TOWNS_COUNT; ++i) {
        towns.push_back(generator.generateTown());
    }

    // Виведемо згенеровані дані в консоль для візуальної перевірки
    std::cout << "\nЗгенеровані міста:\n";
    for (const auto& town : towns) {
        std::cout << "Місто: " << town.getName() 
                  << " | Популяція: " << town.getPopulation() 
                  << " | Висота: " << town.getHeight() << " фт"
                  << " | Погода: " << weatherToString(town.getWeather()) << "\n";
    }

    // а) Заповнення вектора об'єктами міста та переписування у файл Towns.txt
    std::cout << "\nЗапис даних у файл Towns.txt...\n";
    std::ofstream outFile("Towns.txt");
    
    if (!outFile.is_open()) {
        std::cerr << "Помилка відкриття файлу для запису!\n";
        return 1;
    }

    for (const auto& town : towns) {
        town.writeToFile(outFile);
    }
    
    outFile.close();
    std::cout << "Успішно записано " << TOWNS_COUNT << " міст.\n";

    return 0;
}
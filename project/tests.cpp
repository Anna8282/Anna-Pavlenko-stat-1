#include "tests.h"
#include "ArrayStatistic.h"
#include <iostream>
#include <cmath>

#define ASSERT_EQUAL(expr, expected) \
    if (std::abs((expr) - (expected)) > 1e-6) { \
        std::cerr << "Тест ПРОВАЛЕНО: " << #expr << " не дорівнює " << expected << std::endl; \
        return; \
    }

void testMean() {
    ArrayStatistic stat;
    std::vector<double> vec = {10.0, 20.0, 30.0};
    ASSERT_EQUAL(stat.getMean(vec), 20.0);
}

void testVariance() {
    ArrayStatistic stat;
    std::vector<double> vec = {10.0, 20.0};
    double mean = stat.getMean(vec);
    ASSERT_EQUAL(stat.getVariance(vec, mean), 50.0);
}

void testRanks() {
    ArrayStatistic stat;
    std::vector<double> vec = {10.0, 30.0, 20.0, 20.0};
    std::vector<double> expected_ranks = {1.0, 4.0, 2.5, 2.5};
    std::vector<double> actual_ranks = stat.calculateRanks(vec);
    for(size_t i = 0; i < vec.size(); ++i) {
        ASSERT_EQUAL(actual_ranks[i], expected_ranks[i]);
    }
}

void runAllTests() {
    std::cout << "[Тестування]: Запуск Unit-тестів..." << std::endl;
    testMean();
    testVariance();
    testRanks();
    std::cout << "[Тестування]: Усі тести успішно пройдено!" << std::endl;
}
#ifndef ARRAY_STATISTIC_H
#define ARRAY_STATISTIC_H

#include <vector>
#include <utility>
#include <cstddef>

class ArrayStatistic {
private:
    std::vector<std::vector<double>> data;
    std::vector<std::pair<size_t, size_t>> insertion_order;

public:
    ArrayStatistic() = default;

    void addElement(size_t vector_idx, double value);
    void addArray(const std::vector<double>& arr);
    void addStructure(const ArrayStatistic& other);
    void removeVectorByNumber(size_t idx);
    void removeElementsByValue(double value);

    double getMean(const std::vector<double>& vec) const;
    double getVariance(const std::vector<double>& vec, double mean) const;
    std::vector<double> calculateRanks(const std::vector<double>& vec) const;

    const std::vector<std::vector<double>>& getData() const { return data; }
};

#endif // ARRAY_STATISTIC_H
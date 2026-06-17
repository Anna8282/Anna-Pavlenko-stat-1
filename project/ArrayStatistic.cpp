#include "ArrayStatistic.h"
#include <algorithm>

void ArrayStatistic::addElement(size_t vector_idx, double value) {
    if (vector_idx >= data.size()) {
        data.resize(vector_idx + 1);
    }
    data[vector_idx].push_back(value);
    insertion_order.push_back({vector_idx, data[vector_idx].size() - 1});
}

void ArrayStatistic::addArray(const std::vector<double>& arr) {
    data.push_back(arr);
    size_t new_vec_idx = data.size() - 1;
    for (size_t i = 0; i < arr.size(); ++i) {
        insertion_order.push_back({new_vec_idx, i});
    }
}

void ArrayStatistic::addStructure(const ArrayStatistic& other) {
    for (const auto& vec : other.data) {
        addArray(vec);
    }
}

void ArrayStatistic::removeVectorByNumber(size_t idx) {
    if (idx < data.size()) {
        data.erase(data.begin() + idx);
        std::vector<std::pair<size_t, size_t>> updated_order;
        for (const auto& p : insertion_order) {
            if (p.first < idx) {
                updated_order.push_back(p);
            } else if (p.first > idx) {
                updated_order.push_back({p.first - 1, p.second});
            }
        }
        insertion_order = updated_order;
    }
}

void ArrayStatistic::removeElementsByValue(double value) {
    bool found = false;
    for (size_t i = 0; i < data.size(); ++i) {
        auto& vec = data[i];
        auto it = std::remove(vec.begin(), vec.end(), value);
        if (it != vec.end()) {
            vec.erase(it, vec.end());
            found = true;
        }
    }
    if (found) {
        insertion_order.clear();
        for (size_t i = 0; i < data.size(); ++i) {
            for (size_t j = 0; j < data[i].size(); ++j) {
                insertion_order.push_back({i, j});
            }
        }
    }
}

double ArrayStatistic::getMean(const std::vector<double>& vec) const {
    if (vec.empty()) return 0;
    double sum = 0;
    for (double val : vec) sum += val;
    return sum / vec.size();
}

double ArrayStatistic::getVariance(const std::vector<double>& vec, double mean) const {
    if (vec.size() < 2) return 0;
    double sum_sq = 0;
    for (double val : vec) {
        sum_sq += (val - mean) * (val - mean);
    }
    return sum_sq / (vec.size() - 1);
}

std::vector<double> ArrayStatistic::calculateRanks(const std::vector<double>& vec) const {
    size_t n = vec.size();
    std::vector<double> ranks(n);
    std::vector<std::pair<double, size_t>> val_idx(n);
    for (size_t i = 0; i < n; ++i) {
        val_idx[i] = {vec[i], i};
    }
    std::sort(val_idx.begin(), val_idx.end());

    size_t i = 0;
    while (i < n) {
        size_t j = i;
        while (j < n && val_idx[j].first == val_idx[i].first) {
            j++;
        }
        double rank = (i + 1 + j) / 2.0;
        for (size_t k = i; k < j; ++k) {
            ranks[val_idx[k].second] = rank;
        }
        i = j;
    }
    return ranks;
}
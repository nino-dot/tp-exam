#ifndef TEMPLATEKNN_H
#define TEMPLATEKNN_H

#include <vector>
#include <stdexcept>
#include <algorithm>
#include <utility> // pair

template <typename T>
class KNN
{
protected:
    int k;

public:
    KNN() : k(1) {}

    KNN(int k_) : k(k_) {
        if (k <= 0) throw std::runtime_error("KNN: k must be >= 1");
    }

    int getK() const { return k; }

    std::vector<int> findNearestNeighbours(std::vector<T>& trainData, T& target)
    {
        if (trainData.empty()) return {};

        int kk = k;
        if (kk > (int)trainData.size()) kk = (int)trainData.size();

        std::vector<std::pair<double, int>> dist_idx;
        dist_idx.reserve(trainData.size());

        for (int i = 0; i < (int)trainData.size(); ++i) {
            double d = similarityMeasure(trainData[i], target);
            dist_idx.push_back({d, i});
        }

        std::sort(dist_idx.begin(), dist_idx.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });

        std::vector<int> neighbours;
        neighbours.reserve(kk);
        for (int i = 0; i < kk; ++i) neighbours.push_back(dist_idx[i].second);

        return neighbours;
    }

    virtual double similarityMeasure(T& a, T& b) = 0;

    virtual ~KNN() = default;
};

#endif

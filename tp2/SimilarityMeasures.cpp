#include "SimilarityMeasures.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <algorithm>

double euclidean_distance(const std::vector<double>& first,
                          const std::vector<double>& second) {
    if (first.size() != second.size()) {
        throw std::invalid_argument(
            "Euclidean distance requires time series of equal length.");
    }

    double squaredDistance = 0.0;
    for (std::size_t i = 0; i < first.size(); ++i) {
        const double difference = first[i] - second[i];
        squaredDistance += difference * difference;
    }
    return std::sqrt(squaredDistance);
}

double dtw_distance(const std::vector<double>& first,
                    const std::vector<double>& second) {
    const std::size_t rows = first.size() + 1;
    const std::size_t columns = second.size() + 1;
    const double infinity = std::numeric_limits<double>::infinity();

    std::vector<std::vector<double>> costs(
        rows, std::vector<double>(columns, infinity));
    costs[0][0] = 0.0;

    for (std::size_t i = 1; i < rows; ++i) {
        for (std::size_t j = 1; j < columns; ++j) {
            const double difference = first[i - 1] - second[j - 1];
            const double localCost = difference * difference;
            costs[i][j] =
                localCost +
                std::min(costs[i - 1][j],
                         std::min(costs[i][j - 1], costs[i - 1][j - 1]));
        }
    }

    return std::sqrt(costs[first.size()][second.size()]);
}

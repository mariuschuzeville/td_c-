#include "KNN.h"

#include "SimilarityMeasures.h"
#include "TimeSeriesDataset.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

KNN::KNN(int k, const std::string& similarityMeasure)
    : k(k), similarityMeasure(similarityMeasure) {
    if (k <= 0) {
        throw std::invalid_argument("k must be greater than zero.");
    }
    if (similarityMeasure != "dtw" &&
        similarityMeasure != "euclidean_distance" &&
        similarityMeasure != "euclidean") {
        throw std::invalid_argument("Unsupported similarity measure.");
    }
}

int KNN::predict(const TimeSeriesDataset& trainData,
                 const std::vector<double>& timeSeries) const {
    const std::vector<std::vector<double>>& data = trainData.getData();
    const std::vector<int>& labels = trainData.getLabels();
    if (data.empty() || data.size() != labels.size()) {
        throw std::invalid_argument("Training data must contain labeled series.");
    }
    if (static_cast<std::size_t>(k) > data.size()) {
        throw std::invalid_argument("k cannot exceed the number of training samples.");
    }

    std::vector<std::pair<double, int>> neighbors;
    neighbors.reserve(data.size());
    for (std::size_t i = 0; i < data.size(); ++i) {
        neighbors.push_back(std::make_pair(distance(timeSeries, data[i]), labels[i]));
    }
    std::sort(neighbors.begin(), neighbors.end(),
              [](const std::pair<double, int>& first,
                 const std::pair<double, int>& second) {
                  return first.first < second.first;
              });

    std::vector<std::pair<int, int>> votes;
    for (int i = 0; i < k; ++i) {
        const int label = neighbors[static_cast<std::size_t>(i)].second;
        std::size_t voteIndex = 0;
        while (voteIndex < votes.size() && votes[voteIndex].first != label) {
            ++voteIndex;
        }
        if (voteIndex == votes.size()) {
            votes.push_back(std::make_pair(label, 1));
        } else {
            ++votes[voteIndex].second;
        }
    }

    int predictedLabel = votes[0].first;
    int highestVotes = votes[0].second;
    for (std::size_t i = 1; i < votes.size(); ++i) {
        if (votes[i].second > highestVotes) {
            predictedLabel = votes[i].first;
            highestVotes = votes[i].second;
        }
    }
    return predictedLabel;
}

double KNN::evaluate(const TimeSeriesDataset& trainData,
                     const TimeSeriesDataset& testData,
                     const std::vector<int>& groundTruth) const {
    const std::vector<std::vector<double>>& testSeries = testData.getData();
    if (testSeries.size() != groundTruth.size()) {
        throw std::invalid_argument(
            "Ground truth size must match the number of test samples.");
    }
    if (groundTruth.empty()) {
        throw std::invalid_argument("Cannot evaluate an empty test set.");
    }

    std::size_t correctPredictions = 0;
    for (std::size_t i = 0; i < testSeries.size(); ++i) {
        if (predict(trainData, testSeries[i]) == groundTruth[i]) {
            ++correctPredictions;
        }
    }
    return static_cast<double>(correctPredictions) /
           static_cast<double>(groundTruth.size());
}

double KNN::distance(const std::vector<double>& first,
                     const std::vector<double>& second) const {
    if (similarityMeasure == "dtw") {
        return dtw_distance(first, second);
    }
    if (similarityMeasure == "euclidean_distance" ||
        similarityMeasure == "euclidean") {
        return euclidean_distance(first, second);
    }
    return euclidean_distance(first, second);
}

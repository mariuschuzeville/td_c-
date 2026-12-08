#include "TimeSeriesDataset.h"

#include <cmath>

TimeSeriesDataset::TimeSeriesDataset(bool normalize, bool isTrain)
    : normalize(normalize),
      train(isTrain),
      maxLength(0),
      numberOfSamples(0) {}

void TimeSeriesDataset::addTimeSeries(
    const std::vector<double>& timeSeries) {
    addTimeSeriesData(timeSeries);
}

void TimeSeriesDataset::addTimeSeries(const std::vector<double>& timeSeries,
                                      int label) {
    addTimeSeriesData(timeSeries);
    labels.push_back(label);
}

void TimeSeriesDataset::addTimeSeriesData(
    const std::vector<double>& timeSeries) {
    data.push_back(normalize ? normalizeTimeSeries(timeSeries) : timeSeries);
    if (timeSeries.size() > static_cast<std::size_t>(maxLength)) {
        maxLength = static_cast<int>(timeSeries.size());
    }
    numberOfSamples = static_cast<int>(data.size());
}

const std::vector<std::vector<double>>& TimeSeriesDataset::getData() const {
    return data;
}

const std::vector<int>& TimeSeriesDataset::getLabels() const {
    return labels;
}

int TimeSeriesDataset::getMaxLength() const {
    return maxLength;
}

int TimeSeriesDataset::getNumberOfSamples() const {
    return numberOfSamples;
}

bool TimeSeriesDataset::isNormalized() const {
    return normalize;
}

bool TimeSeriesDataset::isTrainingSet() const {
    return train;
}

std::vector<double> TimeSeriesDataset::normalizeTimeSeries(
    const std::vector<double>& timeSeries) const {
    if (timeSeries.empty()) {
        return timeSeries;
    }

    double mean = 0.0;
    for (std::size_t i = 0; i < timeSeries.size(); ++i) {
        mean += timeSeries[i];
    }
    mean /= static_cast<double>(timeSeries.size());

    double variance = 0.0;
    for (std::size_t i = 0; i < timeSeries.size(); ++i) {
        const double difference = timeSeries[i] - mean;
        variance += difference * difference;
    }
    variance /= static_cast<double>(timeSeries.size());
    const double standardDeviation = std::sqrt(variance);

    std::vector<double> normalized;
    normalized.reserve(timeSeries.size());
    for (std::size_t i = 0; i < timeSeries.size(); ++i) {
        normalized.push_back(standardDeviation == 0.0
                                 ? 0.0
                                 : (timeSeries[i] - mean) / standardDeviation);
    }
    return normalized;
}

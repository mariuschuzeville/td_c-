#ifndef TIMESERIESDATASET_H
#define TIMESERIESDATASET_H

#include <vector>

class TimeSeriesDataset {
public:
    TimeSeriesDataset(bool normalize, bool isTrain);

    void addTimeSeries(const std::vector<double>& timeSeries);
    void addTimeSeries(const std::vector<double>& timeSeries, int label);

    const std::vector<std::vector<double>>& getData() const;
    const std::vector<int>& getLabels() const;
    int getMaxLength() const;
    int getNumberOfSamples() const;
    bool isNormalized() const;
    bool isTrainingSet() const;

private:
    bool normalize;
    bool train;
    std::vector<std::vector<double>> data;
    std::vector<int> labels;
    int maxLength;
    int numberOfSamples;

    std::vector<double> normalizeTimeSeries(
        const std::vector<double>& timeSeries) const;
    void addTimeSeriesData(const std::vector<double>& timeSeries);
};

#endif

#ifndef KNN_H
#define KNN_H

#include <string>
#include <vector>

class TimeSeriesDataset;

class KNN {
public:
    KNN(int k, const std::string& similarityMeasure);

    int predict(const TimeSeriesDataset& trainData,
                const std::vector<double>& timeSeries) const;
    double evaluate(const TimeSeriesDataset& trainData,
                    const TimeSeriesDataset& testData,
                    const std::vector<int>& groundTruth) const;

private:
    int k;
    std::string similarityMeasure;

    double distance(const std::vector<double>& first,
                    const std::vector<double>& second) const;
};

#endif

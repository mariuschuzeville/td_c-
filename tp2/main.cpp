#include "GaussianGenerator.h"
#include "KNN.h"
#include "SinWaveGenerator.h"
#include "StepGenerator.h"
#include "TimeSeriesDataset.h"

#include <iostream>
#include <vector>

int main() {
    TimeSeriesDataset trainData(false, true);
    TimeSeriesDataset testData(false, false);

    GaussianGenerator gaussian(0.0, 1.0);
    SinWaveGenerator sine;
    StepGenerator step;

    trainData.addTimeSeries(gaussian.generateTimeSeries(11), 0);
    trainData.addTimeSeries(gaussian.generateTimeSeries(11), 0);
    trainData.addTimeSeries(sine.generateTimeSeries(11), 1);
    trainData.addTimeSeries(sine.generateTimeSeries(11), 1);
    trainData.addTimeSeries(step.generateTimeSeries(11), 2);
    trainData.addTimeSeries(step.generateTimeSeries(11), 2);

    std::vector<int> groundTruth;
    testData.addTimeSeries(gaussian.generateTimeSeries(11));
    groundTruth.push_back(0);
    testData.addTimeSeries(sine.generateTimeSeries(11));
    groundTruth.push_back(1);
    testData.addTimeSeries(step.generateTimeSeries(11));
    groundTruth.push_back(2);

    KNN knnDtw(1, "dtw");
    std::cout << "DTW, k=1: "
              << knnDtw.evaluate(trainData, testData, groundTruth) << '\n';

    KNN knnEuclidean(2, "euclidean_distance");
    std::cout << "Euclidean, k=2: "
              << knnEuclidean.evaluate(trainData, testData, groundTruth) << '\n';

    return 0;
}

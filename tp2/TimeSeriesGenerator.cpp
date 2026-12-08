#include <iostream>
#include "TimeSeriesGenerator.h"

TimeSeriesGenerator::TimeSeriesGenerator() : seed(0) {}

TimeSeriesGenerator::TimeSeriesGenerator(int seed) : seed(seed) {}

void TimeSeriesGenerator::printTimeSeries(const std::vector<double> timeSeries){
    for (std::size_t i = 0; i < timeSeries.size(); ++i){
        if (i > 0){
            std::cout << ' ';
        }
        std::cout << timeSeries[i];
    }
    std::cout << '\n';
}
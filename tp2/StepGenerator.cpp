#include "StepGenerator.h"
#include <cstdlib>
#include <stdexcept>

StepGenerator::StepGenerator(int seed) : TimeSeriesGenerator(seed){
    std::srand(static_cast<unsigned int>(seed));
}

std::vector<double> StepGenerator::generateTimeSeries(int size){
    const std::size_t count = static_cast<std::size_t>(size);
    std::vector<double> timeSeries;
    timeSeries.reserve(count);

    if (count == 0){
        return timeSeries;
    }

    int currentValue = 0;
    timeSeries.push_back(currentValue);

    for (std::size_t i = 1; i < count; ++i){
        if (std::rand()%2 == 0){
            currentValue = std::rand()%101;
        }
        timeSeries.push_back(currentValue);
    }
    return timeSeries;
}

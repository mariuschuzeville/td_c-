#include "SinWaveGenerator.h"

#include <cmath>
#include <stdexcept>

SinWaveGenerator::SinWaveGenerator(double amplitude,
                                   double frequency,
                                   double phase,
                                   int seed)
    : TimeSeriesGenerator(seed),
      amplitude(amplitude),
      frequency(frequency),
      phase(phase) {}

std::vector<double> SinWaveGenerator::generateTimeSeries(int size) {
    if (size < 0) {
        throw std::invalid_argument("Time-series size must be non-negative.");
    }

    std::vector<double> timeSeries;
    timeSeries.reserve(static_cast<std::size_t>(size));

    for (int i = 0; i < size; ++i) {
        timeSeries.push_back(amplitude * std::sin(frequency * i + phase));
    }

    return timeSeries;
}

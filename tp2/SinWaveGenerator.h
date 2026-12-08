#ifndef SINWAVEGENERATOR_H
#define SINWAVEGENERATOR_H

#include "TimeSeriesGenerator.h"

class SinWaveGenerator : public TimeSeriesGenerator {
public:
    explicit SinWaveGenerator(double amplitude = 1.0,
                              double frequency = 1.0,
                              double phase = 0.0,
                              int seed = 0);

    std::vector<double> generateTimeSeries(int size) override;

private:
    double amplitude;
    double frequency;
    double phase;
};

#endif

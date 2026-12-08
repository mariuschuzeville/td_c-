#ifndef GAUSSIANGENERATOR_H
#define GAUSSIANGENERATOR_H

#include "TimeSeriesGenerator.h"
#include <random>

class GaussianGenerator : public TimeSeriesGenerator{
    public:
        GaussianGenerator(double moyenne, double ecarttype, int seed = 0);
        std::vector<double> generateTimeSeries(int size) override;

    private:
        double moyenne;
        double ecarttype;
        std::mt19937 engine;
};

#endif

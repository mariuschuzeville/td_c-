#include "GaussianGenerator.h"
#include <cmath>
#include <stdexcept>

GaussianGenerator::GaussianGenerator(double moyenne, double ecarttype, int seed)
    : TimeSeriesGenerator(seed),
      moyenne(moyenne),
      ecarttype(ecarttype),
      engine(static_cast<std::mt19937::result_type>(seed)){}

std::vector<double> GaussianGenerator::generateTimeSeries(int size){
    if (size < 0){
        throw std::invalid_argument("Time-series size must be non-negative.");
    }

    const std::size_t count = static_cast<std::size_t>(size);
    if (ecarttype == 0.0){
        return std::vector<double>(count, moyenne);
    }

    std::vector<double> timeSeries;
    timeSeries.reserve(count);

    std::uniform_real_distribution<double> uniform(0.0, 1.0);
    const double twoPi = 2.0 * std::acos(-1.0);

    while (timeSeries.size() < count){
        double u1 = uniform(engine);
        while (u1 == 0.0){
            u1 = uniform(engine);
        }
        const double u2 = uniform(engine);
        const double radius = std::sqrt(-2.0 * std::log(u1));
        const double angle = twoPi * u2;
        timeSeries.push_back(moyenne + ecarttype * radius * std::cos(angle));
        if (timeSeries.size() < count){
            timeSeries.push_back(moyenne + ecarttype * radius * std::sin(angle));
        }
    }

    return timeSeries;
}

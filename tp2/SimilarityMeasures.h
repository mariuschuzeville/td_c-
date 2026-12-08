#ifndef SIMILARITYMEASURES_H
#define SIMILARITYMEASURES_H

#include <vector>

double euclidean_distance(const std::vector<double>& first,
                          const std::vector<double>& second);
double dtw_distance(const std::vector<double>& first,
                    const std::vector<double>& second);

#endif

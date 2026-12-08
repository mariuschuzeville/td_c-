#include "HumiditySensor.h"

#include <iostream>

HumiditySensor::HumiditySensor() : Sensor(), accuracyPercent(0) {}

HumiditySensor::HumiditySensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int accuracyPercent) : Sensor(sensorId, model, location, installationYear, samplingRateHz, powerDrawMw, isOutOfOrder), accuracyPercent(accuracyPercent) {}

int HumiditySensor::getAccuracyPercent() const {
    return accuracyPercent;
}

void HumiditySensor::setAccuracyPercent(int accuracyPercent) {
    this->accuracyPercent = accuracyPercent;
}

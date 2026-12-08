#include "WindSensor.h"

#include <iostream>

WindSensor::WindSensor() : Sensor(), bladeCount(0) {}

WindSensor::WindSensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int bladeCount) : Sensor(sensorId, model, location, installationYear, samplingRateHz, powerDrawMw, isOutOfOrder), bladeCount(bladeCount) {}

int WindSensor::getBladeCount() const {
    return bladeCount;
}

void WindSensor::setBladeCount(int bladeCount) {
    this->bladeCount = bladeCount;
}

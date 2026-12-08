#include "TemperatureSensor.h"

#include <iostream>

TemperatureSensor::TemperatureSensor() : Sensor(), measurementRange(0) {}

TemperatureSensor::TemperatureSensor(const std::string& sensorId, const std::string& model, const std::string& location,int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int measurementRange) : Sensor(sensorId, model, location, installationYear, samplingRateHz, powerDrawMw, isOutOfOrder), measurementRange(measurementRange) {}

int TemperatureSensor::getMeasurementRange() const {
    return measurementRange;
}

void TemperatureSensor::setMeasurementRange(int measurementRange) {
    this->measurementRange = measurementRange;
}

std::string TemperatureSensor::getType() const {
    return "TemperatureSensor";
}

void TemperatureSensor::printInfo() const {
    std::cout << "Measurement range : " << measurementRange << std::endl;
}
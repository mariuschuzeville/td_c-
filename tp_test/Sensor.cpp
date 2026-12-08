#include "Sensor.h"

#include <iostream>

Sensor::Sensor(): sensorId(""), model(""), location(""), installationYear(0), samplingRateHz(0.0), powerDrawMw(0.0), isOutOfOrder(false) {}

Sensor::Sensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder) : sensorId(sensorId), model(model), location(location), installationYear(installationYear), samplingRateHz(samplingRateHz), powerDrawMw(powerDrawMw), isOutOfOrder(isOutOfOrder) {}

std::string Sensor::getSensorId() const {
    return sensorId;
}

std::string Sensor::getModel() const {
    return model;
}

std::string Sensor::getLocation() const {
    return location;
}

int Sensor::getInstallationYear() const {
    return installationYear;
}

double Sensor::getSamplingRateHz() const {
    return samplingRateHz;
}

double Sensor::getPowerDrawMw() const {
    return powerDrawMw;
}

bool Sensor::getIsOutOfOrder() const {
    return isOutOfOrder;
}

void Sensor::setSensorId(const std::string& sensorId) {
    this->sensorId = sensorId;
}

void Sensor::setModel(const std::string& model) {
    this->model = model;
}

void Sensor::setLocation(const std::string& location) {
    this->location = location;
}

void Sensor::setInstallationYear(int installationYear) {
    this->installationYear = installationYear;
}

void Sensor::setSamplingRateHz(double samplingRateHz) {
    this->samplingRateHz = samplingRateHz;
}

void Sensor::setPowerDrawMw(double powerDrawMw) {
    this->powerDrawMw = powerDrawMw;
}

void Sensor::setIsOutOfOrder(bool isOutOfOrder) {
    this->isOutOfOrder = isOutOfOrder;
}

void Sensor::calibrate() {
    isOutOfOrder = false;
}

std::string Sensor::getType() const {
    return "Sensor";
}

void Sensor::printInfo() const {
    std::cout << "Sensor of unknown type : " << getType()
              << "\nSensor id : " << sensorId
              << "\nModel : " << model
              << "\nLocation : " << location
              << "\nInstalled in : " << installationYear
              << "\nSampling rate : " << samplingRateHz
              << "\nPower draw : " << powerDrawMw;
    if (isOutOfOrder) {
        std::cout << "\nThis sensor is not working";
    } else {
        std::cout << "\nThis sensor is working";
    }
    std::cout << std::endl;
}
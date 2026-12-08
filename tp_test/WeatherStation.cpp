#include "WeatherStation.h"

#include <algorithm>
#include <iostream>

int WeatherStation::MAX_SENSORS;

WeatherStation::WeatherStation(const std::string& name)
    : name(name) {}

const std::string& WeatherStation::getName() const {
    return name;
}

void WeatherStation::listSensors() const {
    for (const Sensor* sensor : sensors) {
        sensor->printInfo();
    }
}

void WeatherStation::addSensor(Sensor* sensor) {
    std::vector<Sensor*>::iterator position = std::lower_bound(
        sensors.begin(), sensors.end(), sensor->getSensorId(), [](const Sensor* current, const std::string& sensorId) {
            return current->getSensorId() < sensorId;
        });
    sensors.insert(position, sensor);
}

Sensor* WeatherStation::searchSensorById(const std::string& sensorId) const {
    std::vector<Sensor*>::const_iterator sensor = std::lower_bound(sensors.begin(), sensors.end(), sensorId,[](const Sensor* current, const std::string& id) {
            return current->getSensorId() < id;
        });
    return *sensor;
}

void WeatherStation::removeSensorById(const std::string& sensorId) {
    std::vector<Sensor*>::iterator sensor = std::lower_bound(sensors.begin(), sensors.end(), sensorId, [](const Sensor* current, const std::string& id) {
            return current->getSensorId() < id;
        });
    sensors.erase(sensor);
}

#ifndef WEATHER_STATION_H
#define WEATHER_STATION_H

#include "Sensor.h"

#include <string>
#include <vector>

class WeatherStation {
    public:
        static int MAX_SENSORS;
        explicit WeatherStation(const std::string& name);
        const std::string& getName() const;
        void listSensors() const;
        void addSensor(Sensor* sensor);
        Sensor* searchSensorById(const std::string& sensorId) const;
        void removeSensorById(const std::string& sensorId);
        double averagePowerDrawByType(const std::string& type) const;
    private:
        std::string name;
        std::vector<Sensor*> sensors;
};

#endif
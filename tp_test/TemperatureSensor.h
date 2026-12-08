#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H

#include "Sensor.h"

class TemperatureSensor : public Sensor {
    private:
        int measurementRange;

    public:
        TemperatureSensor();
        TemperatureSensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int measurementRange);
        int getMeasurementRange() const;
        void setMeasurementRange(int measurementRange);
        std::string getType() const override;
        void printInfo() const override;
};

#endif
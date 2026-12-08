#ifndef WIND_SENSOR_H
#define WIND_SENSOR_H

#include "Sensor.h"

class WindSensor : public Sensor {
    private:
        int bladeCount;

    public:
        WindSensor();
        WindSensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int bladeCount);
        int getBladeCount() const;
        void setBladeCount(int bladeCount);
};

#endif
#ifndef HUMIDITY_SENSOR_H
#define HUMIDITY_SENSOR_H

#include "Sensor.h"

class HumiditySensor : public Sensor {
    private:
        int accuracyPercent;

    public:
        HumiditySensor();
        HumiditySensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int accuracyPercent);
        int getAccuracyPercent() const;
        void setAccuracyPercent(int accuracyPercent);
};

#endif
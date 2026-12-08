#ifndef SENSOR_H
#define SENSOR_H

#include <string>

class Sensor{
    private :
        std::string sensorId;
        std::string model;
        std::string location;
        int installationYear;
        double samplingRateHz;
        double powerDrawMw;
        bool isOutOfOrder;
    public :
        Sensor();
        Sensor(const std::string& sensorId, const std::string& model, const std::string& location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder);
        Sensor(const Sensor&) = default;
        Sensor& operator=(const Sensor&) = default;
        std::string getSensorId() const;
        std::string getModel() const;
        std::string getLocation() const;
        int getInstallationYear() const;
        double getSamplingRateHz() const;
        double getPowerDrawMw() const;
        bool getIsOutOfOrder() const;
        void setSensorId(const std::string& sensorId);
        void setModel(const std::string& model);
        void setLocation(const std::string& location);
        void setInstallationYear(int installationYear);
        void setSamplingRateHz(double samplingRateHz);
        void setPowerDrawMw(double powerDrawMw);
        void setIsOutOfOrder(bool isOutOfOrder);
        void calibrate();
        virtual std::string getType() const;
        virtual void printInfo() const;
};

#endif
#ifndef ELECTRICITY_DATA_H
#define ELECTRICITY_DATA_H

struct ElectricityData {

    float voltage;
    float current;
    float power;
    float energy;
    float frequency;
    float pf;

    bool isValid;
};

#endif
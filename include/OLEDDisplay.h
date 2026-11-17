#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include "ElectricityData.h"

bool initOLED();

void updateOLEDDisplay(const ElectricityData& data);

#endif
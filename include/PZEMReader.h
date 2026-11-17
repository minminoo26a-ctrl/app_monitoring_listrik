#ifndef PZEM_READER_H
#define PZEM_READER_H

#include "ElectricityData.h"

void initPZEM();

ElectricityData readPZEMData();

void printToSerial(const ElectricityData& data);

#endif
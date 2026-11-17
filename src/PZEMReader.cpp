#include <Arduino.h>
#include <HardwareSerial.h>
#include <math.h>

#include <PZEM004Tv30.h>

#include "config.h"
#include "PZEMReader.h"

HardwareSerial pzemSerial(2);


PZEM004Tv30 pzem(
    pzemSerial,
    PIN_PZEM_RX,
    PIN_PZEM_TX
);

void initPZEM() {

    Serial.println("[PZEM] Sensor siap digunakan");
}

ElectricityData readPZEMData() {

    ElectricityData data = {};

    data.voltage   = pzem.voltage();
    data.current   = pzem.current();
    data.power     = pzem.power();
    data.energy    = pzem.energy();
    data.frequency = pzem.frequency();
    data.pf        = pzem.pf();

    data.isValid =
        isfinite(data.voltage) &&
        isfinite(data.current) &&
        isfinite(data.power) &&
        isfinite(data.energy) &&
        isfinite(data.frequency) &&
        isfinite(data.pf);

    return data;
}


void printToSerial(const ElectricityData& data) {

    Serial.println();
    Serial.println("========== MONITORING LISTRIK ==========");

    if (!data.isValid) {

        Serial.println("[WARNING] Data PZEM tidak valid");

        Serial.println("========================================");

        return;
    }

    Serial.printf("Tegangan  : %.1f V\n", data.voltage);
    Serial.printf("Arus      : %.2f A\n", data.current);
    Serial.printf("Daya      : %.1f W\n", data.power);
    Serial.printf("Energi    : %.3f kWh\n", data.energy);
    Serial.printf("Frekuensi : %.1f Hz\n", data.frequency);
    Serial.printf("Power Fac : %.2f\n", data.pf);

    Serial.println("========================================");
}
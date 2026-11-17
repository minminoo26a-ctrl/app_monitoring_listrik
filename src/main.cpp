#include <Arduino.h>

#include "config.h"
#include "ElectricityData.h"

#include "PZEMReader.h"
#include "OLEDDisplay.h"
#include "WiFiService.h"
#include "FirebaseService.h"


static ElectricityData currentData = {};

static unsigned long lastReadMillis = 0;
static unsigned long lastSendMillis = 0;

void setup() {

    Serial.begin(SERIAL_BAUDRATE);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("    MONITORING LISTRIK ESP32");
    Serial.println("================================");

    initOLED();
    initPZEM();
    initWiFi();

    initFirebase();

    Serial.println();
    Serial.println("[SYSTEM] Semua modul telah diinisialisasi");
    Serial.println("[SYSTEM] Sistem mulai berjalan");
}

void loop() {

    unsigned long currentMillis = millis();
    maintainWiFi();

    if (
        currentMillis - lastReadMillis >= READ_INTERVAL
    ) {

        lastReadMillis = currentMillis;

        currentData = readPZEMData();

        printToSerial(currentData);

        updateOLEDDisplay(currentData);
    }

    if (
        currentData.isValid &&
        isWiFiConnected() &&
        isFirebaseReady() &&
        currentMillis - lastSendMillis >= SEND_INTERVAL
    ) {

        lastSendMillis = currentMillis;

        sendToFirebase(currentData);
    }

}
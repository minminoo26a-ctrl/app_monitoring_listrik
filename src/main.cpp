#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "ElectricityData.h"

#include "PZEMReader.h"
#include "OLEDDisplay.h"
#include "WiFiService.h"
#include "FirebaseService.h"

static ElectricityData currentData = {};

static unsigned long lastReadMillis = 0;
static unsigned long lastSendMillis = 0;

unsigned long yellowLedStart = 0;
bool yellowLedActive = false;

void initStatusLed();
void updateStatusLed();
void indicateFirebaseSuccess();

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
    updateStatusLed();

    if (currentMillis - lastReadMillis >= READ_INTERVAL) {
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
    ) 
    
    {
        lastSendMillis = currentMillis;
        if (sendToFirebase(currentData)) {
            Serial.println("[FIREBASE] Data berhasil dikirim!");
            indicateFirebaseSuccess();
        } else {
            Serial.println("[FIREBASE] Pengiriman data gagal!");
        }
    }
    updateStatusLed();
}

void initStatusLed() {
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_LED_YELLOW, OUTPUT);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_LED_YELLOW, LOW);
}

void updateStatusLed(){
    digitalWrite(
        PIN_LED_RED,
        WiFi.status() == WL_CONNECTED ? LOW : HIGH
    );

    if ( yellowLedActive && millis() - yellowLedStart >= LED_BLINK_DURATION ) {
        digitalWrite(PIN_LED_YELLOW, LOW);
        yellowLedActive = false;
    }
}

void indicateFirebaseSuccess() {
    digitalWrite(PIN_LED_YELLOW, HIGH);
    yellowLedStart = millis();
    yellowLedActive = true;
}
#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "secrets.h"
#include "WiFiService.h"

static unsigned long lastWiFiAttempt = 0;


void initWiFi() {

    WiFi.mode(WIFI_STA);

    WiFi.setAutoReconnect(true);

    WiFi.begin(
        WIFI_SSID,
        WIFI_PASS
    );

    lastWiFiAttempt = millis();

    Serial.println("[WiFi] Memulai koneksi...");
}

bool isWiFiConnected() {

    return WiFi.status() == WL_CONNECTED;
}

void maintainWiFi() {

    if (isWiFiConnected()) {
        return;
    }

    if (
        millis() - lastWiFiAttempt >= WIFI_RETRY_INTERVAL
    ) {

        lastWiFiAttempt = millis();

        Serial.println("[WiFi] Mencoba menghubungkan kembali...");

        WiFi.reconnect();
    }
}
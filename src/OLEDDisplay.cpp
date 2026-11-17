#include <Arduino.h>
#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "OLEDDisplay.h"

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET
);

static bool oledReady = false;

bool initOLED() {

    Wire.begin(
        PIN_OLED_SDA,
        PIN_OLED_SCL
    );

    oledReady = display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_I2C_ADDR
    );

    if (!oledReady) {

        Serial.println("[OLED] Gagal diinisialisasi");

        return false;
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    display.println(F("MONITORING LISTRIK"));
    display.println();
    display.println(F("ESP32 SYSTEM"));
    display.println(F("Inisialisasi..."));

    display.display();

    delay(1500);

    Serial.println("[OLED] Berhasil diinisialisasi");

    return true;
}

void updateOLEDDisplay(const ElectricityData& data) {

    if (!oledReady) {
        return;
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);

    display.println(F("MONITORING LISTRIK"));
    display.println(F("--------------------"));

    if (!data.isValid) {

        display.println();
        display.println(F("PZEM ERROR"));
        display.println(F("Sensor tidak terbaca"));

    } else {

        display.printf("V : %.1f V\n", data.voltage);
        display.printf("I : %.2f A\n", data.current);
        display.printf("P : %.1f W\n", data.power);
        display.printf("E : %.3f kWh\n", data.energy);
        display.printf("F : %.1f Hz\n", data.frequency);
        display.printf("PF: %.2f\n", data.pf);
    }

    display.display();
}
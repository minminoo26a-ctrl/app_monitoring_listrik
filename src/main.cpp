#include <Arduino.h>
#include <HardwareSerial.h>
#include <PZEM004Tv30.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define OLED_I2C_ADDR 0x3C

#define PIN_OLED_SDA 21
#define PIN_OLED_SCL 22

#define PIN_PZEM_RX  16
#define PIN_PZEM_TX  17


struct ElectricityData {
  float voltage;
  float current;
  float power;
  float energy;
  float frequency;
  float pf;
  bool isValid;
};

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
HardwareSerial pzemSerial(2);
PZEM004Tv30 pzem(pzemSerial, 16, 17);

void initOLED();
ElectricityData readPZEMData();
void printToSerial(const ElectricityData& data);
void updateOLEDDisplay(const ElectricityData& data);


void setup() {
  Serial.begin(115200);
  delay(1000);
  initOLED();
}

void loop() {
  ElectricityData currentData = readPZEMData();

  printToSerial(currentData);
  updateOLEDDisplay(currentData);

  delay(2000);
}

void initOLED() {
  Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println("[ERROR] Alo");
  }
}
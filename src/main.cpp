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

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Sistem Monitoring Listrik"));
  display.println(F("Listrik ESP32"));
  display.println(F("Inisialisa...."));
  display.display();
  delay(2000);
}

ElectricityData readPZEMData() {
  ElectricityData data;
  data.voltage = pzem.voltage();
  data.current = pzem.current();
  data.power = pzem.power();
  data.energy = pzem.energy();
  data.frequency = pzem.frequency();
  data.pf = pzem.pf();

  data.isValid = !isnan(data.voltage);

  return data;
}

void printToSerial(const ElectricityData& data) {
  Serial.println(F("<== MONITORING LISTRIK ==>"));
  if (data.isValid) {
    Serial.printf("Tegangan : %.1f V\n", data.voltage);
    Serial.printf("Arus     : %.2f A\n", data.current);
    Serial.printf("Daya     : %.1f W\n", data.power);
    Serial.printf("Energi   : %.3f kWh\n", data.energy);
    Serial.printf("Frekuensi: %.1f Hz\n", data.frequency);
    Serial.printf("PowerFac : %.2f\n", data.pf);
  }else {
    Serial.println(F("W[WARING] Gagal membaca dari sensor PZEM-004T"));
  }
  Serial.println("-----------------------------\n");
}

void updateOLEDDisplay(const ElectricityData& data) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println(F("--- MONITORING LISTRIK ---"));

  if (data.isValid) {
    display.printf("V : %.1f V\n", data.voltage);
    display.printf("I : %.2f A\n", data.current);
    display.printf("P : %.1f W\n", data.power);
    display.printf("E : %.3f kWh\n", data.energy);
    display.printf("PF: %.2f\n", data.pf);
  }else {
    display.println(F("\n[!] Sensor PZEM\n Tidak  Terbaca"));
  }

  display.display()
}
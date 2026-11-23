#ifndef CONFIG_H
#define CONFIG_H 

#include <stdint.h> 

constexpr uint8_t SCREEN_WIDTH  = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr int8_t OLED_RESET     = -1;
constexpr uint8_t OLED_I2C_ADDR = 0x3C;

constexpr uint8_t PIN_OLED_SDA  = 21;
constexpr uint8_t PIN_OLED_SCL   = 22;

constexpr uint8_t PIN_PZEM_RX = 16;
constexpr uint8_t PIN_PZEM_TX = 17;

constexpr uint8_t PIN_LED_RED           = 26;
constexpr uint8_t PIN_LED_YELLOW        = 2;
constexpr uint32_t LED_BLINK_DURATION   = 200UL;

constexpr uint32_t READ_INTERVAL        = 2000UL;
constexpr uint32_t SEND_INTERVAL        = 3000UL;
constexpr uint32_t WIFI_RETRY_INTERVAL  = 10000UL;

constexpr uint32_t SERIAL_BAUDRATE = 115200UL;


static_assert(PIN_PZEM_TX != PIN_PZEM_RX, "PIN_PZEM_TX dan PIN_PZEM_RX tidak boleh sama!!");
static_assert(PIN_OLED_SDA != PIN_OLED_SCL, "PIN_OLED_SDA dan PIN_OLED_SCL tidak boleh sama!!");
static_assert(PIN_LED_RED != PIN_OLED_SDA && PIN_LED_RED != PIN_OLED_SCL, "PIN_LED_RED bentrok dengan pin I2C OLED");
static_assert(PIN_LED_RED != PIN_PZEM_RX && PIN_LED_RED != PIN_PZEM_TX, "PIN_LED_RED bentrok dengan pin UART PZEM!");
static_assert(PIN_LED_YELLOW != PIN_OLED_SDA && PIN_LED_YELLOW != PIN_OLED_SCL, "PIN_LED_YELLOW bentrok dengan pin I2C OLED!");
static_assert(PIN_LED_YELLOW != PIN_PZEM_RX && PIN_LED_YELLOW != PIN_PZEM_TX, "PIN_LED_YELLOW bentrok dengan pin UART PZEM!");
static_assert(PIN_LED_RED != PIN_LED_YELLOW, "PIN_LED_RED dan PIN_LED_YELLOW tidak boleh memakai pin yang sama!");
static_assert(READ_INTERVAL > 0UL && SEND_INTERVAL > 0UL && WIFI_RETRY_INTERVAL > 0UL, "Interval waktu harus lebih besar dari 0!");
static_assert(SERIAL_BAUDRATE > 0UL, "SERIAL_BAUDRATE harus lebih besar dari 0!");

#endif
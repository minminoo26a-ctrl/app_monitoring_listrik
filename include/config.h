#ifndef CONFIG_H
#define CONFIG_H 

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_I2C_ADDR 0x3C

#define PIN_OLED_SDA 21
#define PIN_OLED_SCL 22

// PZEM-004T
#define PIN_PZEM_RX 16
#define PIN_PZEM_TX 17

// Interval pembacaan dan pengiriman
#define READ_INTERVAL 2000
#define SEND_INTERVAL 3000
#define WIFI_RETRY_INTERVAL 10000UL

// Serial 
#define SERIAL_BAUDRATE 115200

#endif
/*
 * XXtra Spicy E22P ESP32-S3 (Seeed XIAO ESP32-S3 + EBYTE E22P-900M30S, 1W / 30 dBm)
 * Same pinout as spicy_m33_esp32s3, adapted for E22P matching spicy_e22p_i2c:
 * GPIO6 (D5) is driven HIGH as SX126X_POWER_EN instead of SX126X_RXEN so
 * RadioLib does not toggle it LOW during TX.
 */

#define LED_POWER 48
#define LED_STATE_ON 1 // State when LED is lit

#define BUTTON_PIN 21 // This is the Program Button
#define BUTTON_NEED_PULLUP

#define ADC_CHANNEL ADC_CHANNEL_0
#define BATTERY_SENSE_RESOLUTION_BITS 12

// I2C on D6 (GPIO43) / D7 (GPIO44) - GPS omitted because pins conflict with I2C
#define USCREEN_SSD1306
#define I2C_SDA 43
#define I2C_SCL 44

// XIAO S3 + E22P LoRa module
#define USE_SX1262

#define LORA_MISO 8
#define LORA_SCK 7
#define LORA_MOSI 9
#define LORA_CS 5
#define LORA_RESET 3
#define LORA_DIO1 2

#ifdef USE_SX1262
#define SX126X_CS LORA_CS
#define SX126X_DIO1 LORA_DIO1
#define SX126X_BUSY 4
#define SX126X_RESET LORA_RESET

// Hold GPIO6 (D5) HIGH during RX/TX (LOW in sleep) to enable E22P module
// Do NOT define SX126X_RXEN so RadioLib leaves it as RADIOLIB_NC
#define SX126X_POWER_EN 6
#define SX126X_TXEN RADIOLIB_NC
#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_DIO3_TCXO_VOLTAGE 1.8
#define SX126X_MAX_POWER 22
#define TX_GAIN_LORA 8
#endif

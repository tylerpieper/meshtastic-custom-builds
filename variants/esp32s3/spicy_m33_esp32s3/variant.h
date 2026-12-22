/*
 * XXtra Spicy M33 ESP32-S3 (Seeed XIAO ESP32-S3 + EBYTE E22-900M33S, 2W / 33 dBm)
 * Based on Seeed XIAO ESP32-S3 variant with I2C on D6/D7 (GPIO43/44) and
 * SX1262 chip power clamped to 8 dBm (TX_GAIN_LORA left at default 0).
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

// XIAO S3 + E22-900M33S LoRa module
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

// DIO2 controls the TX side of the RF switch; TCXO is 1.8V via DIO3
#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_RXEN 6
#define SX126X_TXEN RADIOLIB_NC
#define SX126X_DIO3_TCXO_VOLTAGE 1.8

#ifndef SX126X_MAX_POWER
#define SX126X_MAX_POWER 8
#endif
#endif

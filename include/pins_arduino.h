#pragma once

// ESP32-S3 N16R8, pinout exato da sua foto

// TFT ST7735
#define TFT_RST   8
#define TFT_DC    9
#define TFT_CS    10
#define TFT_MOSI  11
#define TFT_SCK   12

// Botoes, todos para GND
#define BTN_UP    38
#define BTN_DOWN  39
#define BTN_LEFT  40
#define BTN_RIGHT 41
#define BTN_OK    42
#define BTN_BACK  2

// SPI dos radios
#define RF_MISO   16
#define RF_MOSI   17
#define RF_SCK    18

// CC1101 433 MHz
#define CC1101_CS   15
#define CC1101_GDO0 7

// nRF24L01+ PA/LNA
#define NRF24_CS  5
#define NRF24_CE  4
#define NRF24_IRQ 6

// SD no slot da tela
#define SD_MISO   13
#define SD_MOSI   11
#define SD_SCK    12
#define SD_CS     21

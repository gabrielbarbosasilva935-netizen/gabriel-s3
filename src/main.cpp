#include <WiFi.h>
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <RadioLib.h>
#include <RF24.h>
#include "pins_arduino.h"

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

SPIClass spiRF(FSPI);
CC1101 radio = new Module(CC1101_CS, CC1101_GDO0, RADIOLIB_NC, RADIOLIB_NC, spiRF);
RF24 nrf(NRF24_CE, NRF24_CS);

int menu = 0;
const char* itens[] = {"WiFi Scan", "CC1101 Status", "nRF24 Status", "SD Status", "Sobre"};
const int totalItens = 5;

bool apertou(uint8_t pino) {
  if (digitalRead(pino) == LOW) {
    delay(120);
    while (digitalRead(pino) == LOW) { delay(10); }
    return true;
  }
  return false;
}

void desenhaMenu() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 5);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println("GABRIEL S3");
  tft.setTextColor(ST77XX_WHITE);
  for (int i = 0; i < totalItens; i++) {
    tft.setCursor(10, 25 + i * 18);
    if (i == menu) tft.print("> ");
    else tft.print("  ");
    tft.println(itens[i]);
  }
}

void mostraMsg(String titulo, String linha1, String linha2) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 5);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println(titulo);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(5, 30);
  tft.println(linha1);
  tft.setCursor(5, 50);
  tft.println(linha2);
  tft.setCursor(5, 120);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("BACK p/ voltar");
  while (!apertou(BTN_BACK)) { delay(10); }
  desenhaMenu();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);

  pinMode(TFT_CS, OUTPUT);
  pinMode(CC1101_CS, OUTPUT);
  pinMode(NRF24_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  digitalWrite(CC1101_CS, HIGH);
  digitalWrite(NRF24_CS, HIGH);

  // SPI tela + SD
  SPI.begin(TFT_SCK, SD_MISO, TFT_MOSI, TFT_CS);

  // SPI radios
  spiRF.begin(RF_SCK, RF_MISO, RF_MOSI, CC1101_CS);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);

  // SD
  bool sdOk = SD.begin(SD_CS);

  // CC1101 em standby, sem transmitir
  int ccState = radio.begin(433.92);
  radio.setOutputPower(0);

  // nRF24 em standby
  nrf.begin(&spiRF);
  nrf.setPALevel(RF24_PA_MIN);
  nrf.stopListening();

  mostraMsg("BOOT OK", sdOk ? "SD: OK" : "SD: FALHOU", ccState == RADIOLIB_ERR_NONE ? "CC1101: OK" : "CC1101: FALHOU");
  desenhaMenu();
}

void loop() {
  if (apertou(BTN_UP)) { menu = (menu + totalItens - 1) % totalItens; desenhaMenu(); }
  if (apertou(BTN_DOWN)) { menu = (menu + 1) % totalItens; desenhaMenu(); }

  if (apertou(BTN_OK)) {
    if (menu == 0) {
      WiFi.mode(WIFI_STA);
      int n = WiFi.scanNetworks();
      mostraMsg("WIFI SCAN", "Redes: " + String(n), n > 0 ? WiFi.SSID(0) : "Nenhuma");
    }
    if (menu == 1) mostraMsg("CC1101", "Freq: 433.92 MHz", "Modo: standby");
    if (menu == 2) mostraMsg("nRF24", "Modo: standby", "PA: MIN");
    if (menu == 3) mostraMsg("SD", SD.begin(SD_CS) ? "Cartao OK" : "Sem cartao", "CS: GPIO21");
    if (menu == 4) mostraMsg("SOBRE", "Gabriel S3", "Bruce-like base");
  }
}

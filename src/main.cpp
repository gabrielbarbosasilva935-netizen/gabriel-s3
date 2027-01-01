#include <Arduino.h>
#include <WiFi.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "board_pins.h"

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);
int menu = 0;
const char* itens[] = {"WiFi Scan", "Botoes Teste", "SD Status", "Radios Pinos", "Sobre"};
const int totalItens = 5;
bool sdOk = false;

bool apertou(uint8_t pino) {
  if (digitalRead(pino) == LOW) {
    delay(120);
    while (digitalRead(pino) == LOW) delay(10);
    return true;
  }
  return false;
}

void desenhaMenu() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 5);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println("GABRIEL S3 V3");
  tft.setTextColor(ST77XX_WHITE);
  for (int i = 0; i < totalItens; i++) {
    tft.setCursor(10, 25 + i * 18);
    tft.print(i == menu ? "> " : "  ");
    tft.println(itens[i]);
  }
}

void mostraMsg(String titulo, String l1, String l2) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 5);
  tft.setTextColor(ST77XX_YELLOW);
  tft.println(titulo);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(5, 30); tft.println(l1);
  tft.setCursor(5, 50); tft.println(l2);
  tft.setCursor(5, 120);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("BACK p/ voltar");
  while (!apertou(BTN_BACK)) delay(10);
  desenhaMenu();
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
  pinMode(CC1101_CS, OUTPUT);
  pinMode(NRF24_CS, OUTPUT);
  pinMode(NRF24_CE, OUTPUT);
  digitalWrite(CC1101_CS, HIGH);
  digitalWrite(NRF24_CS, HIGH);
  digitalWrite(NRF24_CE, LOW);

  tft.initR(INITR_GREENTAB);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_RED); delay(600);
  tft.fillScreen(ST77XX_GREEN); delay(600);
  tft.fillScreen(ST77XX_BLUE); delay(600);

  SPI.begin(TFT_SCK, SD_MISO, TFT_MOSI, SD_CS);
  sdOk = SD.begin(SD_CS);

  mostraMsg("BOOT OK", sdOk ? "SD: OK" : "SD: FALHOU", "Tela: OK");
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
    if (menu == 1) mostraMsg("BOTOES", "Up/Down OK", "BACK p/ voltar");
    if (menu == 2) mostraMsg("SD", sdOk ? "Cartao OK" : "Sem cartao", "CS: GPIO21");
    if (menu == 3) mostraMsg("RADIOS", "CC1101 CS15 GDO0 7", "nRF24 CS5 CE4");
    if (menu == 4) mostraMsg("SOBRE", "Gabriel S3 V3", "Base sem radio");
  }
}

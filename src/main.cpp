#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

#define TFT_RST 8
#define TFT_DC 9
#define TFT_CS 10
#define TFT_MOSI 11
#define TFT_SCK 12

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);
int n = 0;

void mostra(uint16_t cor) {
  n++;
  tft.fillScreen(cor);
  tft.setTextSize(4);
  tft.setCursor(40, 60);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(n);
  Serial.println(n);
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  tft.initR(INITR_GREENTAB);
  tft.setRotation(0);
}

void loop() {
  mostra(ST77XX_RED);
  mostra(ST77XX_GREEN);
  mostra(ST77XX_BLUE);
}

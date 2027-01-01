#include <Arduino.h>
#include <WiFi.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
void bleScan() {
  cabecalho("Bluetooth BLE");
  tft.setCursor(5, 30);
  tft.println("BLE desativado");
  tft.setCursor(5, 50);
  tft.println("por enquanto");
  esperaBack();
}
#include <RF24.h>
#include <ELECHOUSE_CC1101_SRC_DRV.h>

#define TFT_RST 8
#define TFT_DC 9
#define TFT_CS 10
#define TFT_MOSI 11
#define TFT_SCK 12
#define BTN_UP 38
#define BTN_DOWN 39
#define BTN_LEFT 40
#define BTN_RIGHT 41
#define BTN_OK 42
#define BTN_BACK 2
#define RF_MISO 16
#define RF_MOSI 17
#define RF_SCK 18
#define CC1101_CS 15
#define CC1101_GDO0 7
#define NRF24_CS 5
#define NRF24_CE 4
#define SD_MISO 13
#define SD_CS 21

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);
RF24 radio(NRF24_CE, NRF24_CS);

int menu = 0;
const char* itens[] = {"WiFi", "Bluetooth", "RF 433 CC1101", "nRF24 Scanner", "SD Card", "Sistema", "Detector Interf.", "Grafico RF", "Logger RF p/ SD"};
const int totalItens = 9;

bool apertou(uint8_t pino) {
  if (digitalRead(pino) == LOW) {
    delay(150);
    while (digitalRead(pino) == LOW) delay(10);
    return true;
  }
  return false;
}

void cabecalho(String titulo) {
  tft.fillScreen(ST77XX_BLACK);
  tft.fillRect(0, 0, 160, 16, ST77XX_RED);
  tft.setTextSize(1);
  tft.setCursor(5, 4);
  tft.setTextColor(ST77XX_WHITE);
  tft.println(titulo);
  tft.setTextColor(ST77XX_WHITE);
}

void esperaBack() {
  tft.setCursor(5, 115);
  tft.setTextColor(ST77XX_CYAN);
  tft.println("BACK p/ voltar");
  while (!apertou(BTN_BACK)) delay(10);
}

void desenhaMenu() {
  cabecalho("GABRIEL S3");
  int inicio = menu >= 6 ? menu - 5 : 0;
  for (int i = 0; i < 6; i++) {
    int idx = inicio + i;
    if (idx >= totalItens) break;
    int y = 22 + i * 16;
    if (idx == menu) tft.fillRect(2, y - 2, 156, 14, ST77XX_RED);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(8, y);
    tft.println(itens[idx]);
  }
}

void wifiScan() {
  cabecalho("WiFi Scan");
  tft.setCursor(5, 25); tft.println("Escaneando...");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  int n = WiFi.scanNetworks();
  cabecalho("WiFi: " + String(n) + " redes");
  for (int i = 0; i < n && i < 6; i++) {
    tft.setCursor(5, 22 + i * 15);
    tft.print(WiFi.SSID(i).substring(0, 14));
    tft.print(" ");
    tft.print(WiFi.RSSI(i));
    tft.print("dBm");
  }
  if (n == 0) { tft.setCursor(5, 25); tft.println("Nenhuma rede"); }
  esperaBack();
}

void bleScan() {
  cabecalho("Bluetooth BLE");
  tft.setCursor(5, 25); tft.println("Escaneando 5s...");
  BLEDevice::init("");
  BLEScan* scan = BLEDevice::getScan();
  scan->setActiveScan(true);
  BLEScanResults res = scan->start(5, false);
  int n = res.getCount();
  cabecalho("BLE: " + String(n) + " disp.");
  for (int i = 0; i < n && i < 6; i++) {
    BLEAdvertisedDevice d = res.getDevice(i);
    String nome = d.haveName() ? String(d.getName().c_str()) : String(d.getAddress().toString().c_str());
    tft.setCursor(5, 22 + i * 15);
    tft.print(nome.substring(0, 16));
    tft.print(" ");
    tft.print(d.getRSSI());
  }
  if (n == 0) { tft.setCursor(5, 25); tft.println("Nada encontrado"); }
  scan->clearResults();
  esperaBack();
}

void iniciaCC1101() {
  ELECHOUSE_cc1101.setSpiPin(RF_SCK, RF_MISO, RF_MOSI, CC1101_CS);
  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setMHZ(433.92);
  ELECHOUSE_cc1101.SetRx();
}

void rf433() {
  iniciaCC1101();
  while (!apertou(BTN_BACK)) {
    int rssi = ELECHOUSE_cc1101.getRssi();
    cabecalho("RF 433.92 MHz");
    tft.setCursor(5, 30);
    tft.setTextSize(2);
    tft.print(rssi);
    tft.println(" dBm");
    tft.setTextSize(1);
    int barra = map(constrain(rssi, -100, -30), -100, -30, 0, 150);
    tft.drawRect(5, 65, 150, 12, ST77XX_WHITE);
    tft.fillRect(5, 65, barra, 12, ST77XX_RED);
    tft.setCursor(5, 115);
    tft.setTextColor(ST77XX_CYAN);
    tft.println("BACK p/ voltar");
    delay(200);
  }
}

void nrfScan() {
  SPI.begin(RF_SCK, RF_MISO, RF_MOSI, NRF24_CS);
  bool ok = radio.begin(&SPI);
  cabecalho("nRF24 Scanner");
  if (!ok) {
    tft.setCursor(5, 30); tft.println("nRF24 nao respondeu");
    tft.setCursor(5, 50); tft.println("Confere CE4 CS5");
    esperaBack();
    return;
  }
  radio.setAutoAck(false);
  radio.stopListening();
  while (!apertou(BTN_BACK)) {
    cabecalho("nRF24 2.4GHz");
    for (int ch = 0; ch < 64; ch++) {
      radio.setChannel(ch);
      radio.startListening();
      delayMicroseconds(130);
      bool sinal = radio.testCarrier();
      radio.stopListening();
      int x = 5 + (ch % 32) * 4;
      int y = ch < 32 ? 80 : 40;
      if (sinal) tft.fillRect(x, y - 25, 3, 25, ST77XX_RED);
      else tft.fillRect(x, y - 3, 3, 3, ST77XX_GREEN);
    }
    tft.setCursor(5, 115);
    tft.setTextColor(ST77XX_CYAN);
    tft.println("BACK p/ voltar");
    delay(300);
  }
}

void sdCard() {
  cabecalho("SD Card");
  SPI.begin(TFT_SCK, SD_MISO, TFT_MOSI, SD_CS);
  if (!SD.begin(SD_CS)) {
    tft.setCursor(5, 30); tft.println("SD nao encontrado");
    tft.setCursor(5, 50); tft.println("CS GPIO21");
    esperaBack();
    return;
  }
  uint64_t mb = SD.cardSize() / (1024 * 1024);
  tft.setCursor(5, 22);
  tft.print("Tamanho: "); tft.print((int)mb); tft.println(" MB");
  File root = SD.open("/");
  int linha = 0;
  while (true) {
    File f = root.openNextFile();
    if (!f || linha >= 5) break;
    tft.setCursor(5, 40 + linha * 14);
    tft.print(f.isDirectory() ? "[DIR] " : "");
    tft.println(String(f.name()).substring(0, 18));
    linha++;
    f.close();
  }
  esperaBack();
}

void sistema() {
  cabecalho("Sistema");
  tft.setCursor(5, 25); tft.println("ESP32-S3 N16R8");
  tft.setCursor(5, 45); tft.print("Heap livre: ");
  tft.println(ESP.getFreeHeap() / 1024);
  tft.setCursor(5, 65); tft.print("CPU: ");
  tft.print(ESP.getCpuFreqMHz()); tft.println(" MHz");
  tft.setCursor(5, 85); tft.print("Flash: ");
  tft.print(ESP.getFlashChipSize() / (1024 * 1024)); tft.println(" MB");
  esperaBack();
}

void detectorInterferencia() {
  iniciaCC1101();
  int alertas = 0;
  while (!apertou(BTN_BACK)) {
    int rssi = ELECHOUSE_cc1101.getRssi();
    bool forte = rssi > -60;
    if (forte) alertas++;
    cabecalho("Detector 433MHz");
    tft.setCursor(5, 30); tft.setTextSize(2);
    tft.setTextColor(forte ? ST77XX_RED : ST77XX_GREEN);
    tft.println(forte ? "SINAL FORTE!" : "Ambiente limpo");
    tft.setTextSize(1); tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(5, 65); tft.print("RSSI: "); tft.print(rssi); tft.println(" dBm");
    tft.setCursor(5, 85); tft.print("Alertas: "); tft.println(alertas);
    tft.setCursor(5, 115); tft.setTextColor(ST77XX_CYAN);
    tft.println("BACK p/ voltar");
    delay(300);
  }
}

void graficoRF() {
  iniciaCC1101();
  int hist[150];
  for (int i = 0; i < 150; i++) hist[i] = -100;
  while (!apertou(BTN_BACK)) {
    for (int i = 0; i < 149; i++) hist[i] = hist[i + 1];
    hist[149] = ELECHOUSE_cc1101.getRssi();
    cabecalho("Grafico RF 433");
    for (int x = 0; x < 150; x++) {
      int h = map(constrain(hist[x], -100, -30), -100, -30, 0, 75);
      tft.drawLine(5 + x, 105, 5 + x, 105 - h, ST77XX_RED);
    }
    tft.setCursor(5, 115); tft.setTextColor(ST77XX_CYAN);
    tft.println("BACK p/ voltar");
    delay(100);
  }
}

void loggerRF() {
  cabecalho("Logger RF");
  SPI.begin(TFT_SCK, SD_MISO, TFT_MOSI, SD_CS);
  if (!SD.begin(SD_CS)) {
    tft.setCursor(5, 30); tft.println("SD nao encontrado");
    esperaBack();
    return;
  }
  iniciaCC1101();
  File f = SD.open("/log_rf.csv", FILE_APPEND);
  f.println("tempo_ms,rssi_dbm");
  int amostras = 0;
  while (!apertou(BTN_BACK)) {
    int rssi = ELECHOUSE_cc1101.getRssi();
    f.print(millis()); f.print(","); f.println(rssi);
    f.flush();
    amostras++;
    cabecalho("Gravando log_rf.csv");
    tft.setCursor(5, 35); tft.print("Amostras: "); tft.println(amostras);
    tft.setCursor(5, 60); tft.print("RSSI: "); tft.print(rssi); tft.println(" dBm");
    tft.setCursor(5, 115); tft.setTextColor(ST77XX_CYAN);
    tft.println("BACK p/ parar");
    delay(500);
  }
  f.close();
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
  pinMode(CC1101_CS, OUTPUT); digitalWrite(CC1101_CS, HIGH);
  pinMode(NRF24_CS, OUTPUT); digitalWrite(NRF24_CS, HIGH);
  tft.initR(INITR_GREENTAB);
  tft.setRotation(1);
  desenhaMenu();
}

void loop() {
  if (apertou(BTN_UP)) { menu = (menu + totalItens - 1) % totalItens; desenhaMenu(); }
  if (apertou(BTN_DOWN)) { menu = (menu + 1) % totalItens; desenhaMenu(); }
  if (apertou(BTN_OK)) {
    if (menu == 0) wifiScan();
    if (menu == 1) bleScan();
    if (menu == 2) rf433();
    if (menu == 3) nrfScan();
    if (menu == 4) sdCard();
    if (menu == 5) sistema();
    if (menu == 6) detectorInterferencia();
    if (menu == 7) graficoRF();
    if (menu == 8) loggerRF();
    desenhaMenu();
  }
}

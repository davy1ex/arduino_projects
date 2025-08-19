#include <Adafruit_GFX.h>         // Core graphics library
#include <Adafruit_ST7735.h>      // Hardware-specific library for ST7735
#include <SPI.h>
#include <Fonts/FreeSans9pt7b.h>  // Крупный и красивый шрифт FreeSans

#if defined(ARDUINO_FEATHER_ESP32) // Feather Huzzah32
  #define TFT_CS  14
  #define TFT_RST 15
  #define TFT_DC  32
#elif defined(ESP8266)
  #define TFT_CS  4
  #define TFT_RST 16
  #define TFT_DC  5
#else
  #define TFT_CS  10
  #define TFT_RST 9   // Or set to -1 and connect to Arduino RESET pin
  #define TFT_DC  8
#endif

#define BUTTON_PIN 2  // Пин, куда подключена кнопка

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

bool screenOn = true;

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Настраиваем пин кнопки с подтяжкой
  Serial.println(F("Hello! ST77xx TFT Test"));

  // Инициализация дисплея, здесь для 1.44" TFT с зеленой табличкой
  tft.initR(INITR_MINI160x80_PLUGIN);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  // Установка шрифта FreeSans, размера 1 (по умолчанию)
  tft.setFont(&FreeSans9pt7b);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK); // Белый текст с черным фоном

  // Установка позиции курсора (смещена по вертикали для лучшей видимости)
  tft.setCursor(0, 30);

  // Печать текста
  tft.print(F("Anya <3 my love"));
}

void loop() {
  // Проверяем кнопку (активна низким уровнем)
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50); // антидребезг
    while (digitalRead(BUTTON_PIN) == LOW); // ждём отпускания кнопки

    screenOn = !screenOn; // переключаем состояние экрана

    if (screenOn) {
      // Включаем экран - рисуем текст
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(0, 30);
      tft.setFont(&FreeSans9pt7b);
      tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
      tft.print(F("Hello"));
    } else {
      // Выключаем экран — заливаем черным
      tft.setFont();               // сброс шрифта (стандартный)
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(0, 30);
      tft.setFont(&FreeSans9pt7b);
      tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
      tft.print(F("World"));
      
    }
  }
}

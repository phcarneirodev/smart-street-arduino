#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define LDR_PIN A0
#define LED_PIN 7
#define RELAY_PIN 8

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  Serial.begin(9600);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
}

void loop() {
  int valorLDR = analogRead(LDR_PIN);

  bool noite = valorLDR > 700;

  if (noite) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("RUA INTELIGENTE");

  display.setCursor(0, 18);
  display.print("LDR: ");
  display.println(valorLDR);

  display.setCursor(0, 34);
  display.print("Modo: ");
  display.println(noite ? "NOITE" : "DIA");

  display.setCursor(0, 50);
  display.print("LED/Rele: ");
  display.println(noite ? "ON" : "OFF");

  display.display();

  delay(200);
}
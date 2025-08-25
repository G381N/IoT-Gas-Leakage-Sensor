#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin definitions
const int gasSensorPin = 2;     // Digital output from MQ-2
const int ledPin = 13;          // Red LED
const int buzzerPin = 12;       // Buzzer

void setup() {
  pinMode(gasSensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);

  // Initialize OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed!");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Gas Leak Monitor");
  display.display();
  delay(2000);
}

void loop() {
  int gasState = digitalRead(gasSensorPin); // HIGH = no gas, LOW = gas detected

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Gas Status:");

  if (gasState == LOW) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

    display.setTextSize(2);
    display.setCursor(0, 20);
    display.println("GAS LEAK!");
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);

    display.setTextSize(2);
    display.setCursor(0, 20);
    display.println("Safe :)");
  }

  display.display();
  delay(500);
}

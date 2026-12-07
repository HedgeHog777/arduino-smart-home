// Витяг з розділу 3.1.3, стор. 64–65.
// Підігрів підлоги: LM35, реле, кнопка ручного режиму, LCD 16x2,
// два світлодіоди стану.

#include <LiquidCrystal.h>

const int tempSensorPin = A0;
const int relayPin = 7;
const int buttonPin = 8;
const int ledGreen = 9;
const int ledRed = 10;

bool manualOverride = false;
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int lowerThreshold = 20;
const int upperThreshold = 25;

void setup() {
    pinMode(relayPin, OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledGreen, OUTPUT);
    pinMode(ledRed, OUTPUT);
    lcd.begin(16, 2);
}

void loop() {
    int sensorValue = analogRead(tempSensorPin);
    float voltage = sensorValue * 5.0 / 1023.0;
    float temperature = (voltage - 0.5) * 100; // Формула для LM35

    if (!manualOverride) {
        if (temperature < lowerThreshold) {
            digitalWrite(relayPin, HIGH);
            digitalWrite(ledRed, HIGH);
            digitalWrite(ledGreen, LOW);
        } else if (temperature > upperThreshold) {
            digitalWrite(relayPin, LOW);
            digitalWrite(ledRed, LOW);
            digitalWrite(ledGreen, HIGH);
        }
    }

    if (digitalRead(buttonPin) == LOW) {
        manualOverride = !manualOverride;
        delay(500); // Антидребезг
    }

    lcd.setCursor(0, 0);
    lcd.print("Temperature: ");
    lcd.print(temperature);
    lcd.setCursor(0, 1);
    lcd.print(manualOverride ? "Manual Override" : "System Active");

    delay(1000);
}

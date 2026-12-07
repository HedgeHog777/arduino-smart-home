// Витяг з розділу 3.1.2, стор. 61–62.
// Контроль високої температури: аналоговий датчик LM35,
// матричний дисплей MAX72xx та звуковий сигналізатор.

#include <Adafruit_GFX.h>
#include <Max72xxPanel.h>

const int tempSensorPin = A0;
const int buzzerPin = 8;
const int threshold = 30;

const int pinCS = 10;
Max72xxPanel matrix = Max72xxPanel(pinCS, 4, 1);

void setup() {
    pinMode(buzzerPin, OUTPUT);
    matrix.setIntensity(3);
    matrix.setRotation(0, 1);
}

void loop() {
    int sensorValue = analogRead(tempSensorPin);
    float voltage = sensorValue * 5.0 / 1023.0;
    float temperature = (voltage - 0.5) * 100; // Формула для LM35

    matrix.fillScreen(LOW);
    matrix.setCursor(1, 0);
    matrix.print(temperature);
    matrix.write();

    if (temperature > threshold) {
        digitalWrite(buzzerPin, HIGH);
    } else {
        digitalWrite(buzzerPin, LOW);
    }

    delay(1000);
}

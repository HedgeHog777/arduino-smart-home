// Витяг з розділу 3.1.4, стор. 67–69.
// Керування вікном серводвигуном: ручні кнопки та автоматичне
// відкриття/закриття за температурними порогами.
// У цьому варіанті використано аналогове зчитування A0.

#include <Servo.h>

const int tempSensorPin = A0;
const int openButtonPin = 8;
const int closeButtonPin = 9;
const int ledOpen = 10;
const int ledClose = 11;
const int ledMoving = 12;

const int tempThresholdOpen = 25;
const int tempThresholdClose = 20;

Servo windowServo;
const int servoPin = 6;
bool isManualMode = false;
int windowPosition = 0; // 0 = закрито, 90 = відкрито

void setup() {
    pinMode(openButtonPin, INPUT_PULLUP);
    pinMode(closeButtonPin, INPUT_PULLUP);
    pinMode(ledOpen, OUTPUT);
    pinMode(ledClose, OUTPUT);
    pinMode(ledMoving, OUTPUT);

    windowServo.attach(servoPin);
    windowServo.write(0);

    digitalWrite(ledOpen, LOW);
    digitalWrite(ledClose, HIGH);
    digitalWrite(ledMoving, LOW);
    Serial.begin(9600);
}

void loop() {
    int tempValue = analogRead(tempSensorPin);
    float temperature = (tempValue * 5.0 / 1023.0) * 100.0;

    if (digitalRead(openButtonPin) == LOW) {
        isManualMode = true;
        openWindow();
    } else if (digitalRead(closeButtonPin) == LOW) {
        isManualMode = true;
        closeWindow();
    }

    if (!isManualMode) {
        if (temperature > tempThresholdOpen && windowPosition == 0) {
            openWindow();
        } else if (temperature < tempThresholdClose && windowPosition == 90) {
            closeWindow();
        }
    }

    Serial.print("Temperature: ");
    Serial.println(temperature);
    delay(500);
}

void openWindow() {
    digitalWrite(ledMoving, HIGH);
    windowServo.write(90);
    delay(2000);
    windowPosition = 90;
    digitalWrite(ledMoving, LOW);
    digitalWrite(ledOpen, HIGH);
    digitalWrite(ledClose, LOW);
}

void closeWindow() {
    digitalWrite(ledMoving, HIGH);
    windowServo.write(0);
    delay(2000);
    windowPosition = 0;
    digitalWrite(ledMoving, LOW);
    digitalWrite(ledOpen, LOW);
    digitalWrite(ledClose, HIGH);
}

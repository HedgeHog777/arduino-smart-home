// Додаток А, стор. 87–90.
// Контролер вікна з DHT11/DHT22, сервоприводом та кнопкою.
// У додатку визначено DHT11, але коментар допускає DHT22.

#include <Servo.h>
#include <DHT.h>

const int servoPin = 9;
const int dhtPin = 2;
const int buttonPin = 3;

#define DHTTYPE DHT11
DHT dht(dhtPin, DHTTYPE);

Servo windowServo;
bool isWindowOpen = false;
bool lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

const float thresholdTemp = 25.0;

void setup() {
    pinMode(buttonPin, INPUT_PULLUP);
    windowServo.attach(servoPin);
    dht.begin();
    windowServo.write(0);
    Serial.begin(9600);
}

void loop() {
    int reading = digitalRead(buttonPin);

    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (reading == LOW) {
            isWindowOpen = !isWindowOpen;
            windowServo.write(isWindowOpen ? 90 : 0);
        }
    }
    lastButtonState = reading;

    float temperature = dht.readTemperature();

    if (temperature > thresholdTemp) {
        isWindowOpen = true;
        windowServo.write(90);
    } else {
        isWindowOpen = false;
        windowServo.write(0);
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" | Window State: ");
    Serial.println(isWindowOpen ? "Open" : "Closed");
}

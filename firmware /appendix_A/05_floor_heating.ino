// Додаток А, стор. 92–94.
// Автоматичний підігрів підлоги: DHT11/DHT22 та реле.
// Гістерезис: увімкнення нижче 20 °C, вимкнення вище 25 °C.

#include <DHT.h>

const int relayPin = 8;
const int dhtPin = 2;

#define DHTTYPE DHT11
DHT dht(dhtPin, DHTTYPE);

const float thresholdTempLow = 20.0;
const float thresholdTempHigh = 25.0;

bool isHeatingOn = false;

void setup() {
    pinMode(relayPin, OUTPUT);
    dht.begin();
    Serial.begin(9600);
    digitalWrite(relayPin, LOW);
}

void loop() {
    float temperature = dht.readTemperature();

    if (temperature < thresholdTempLow && !isHeatingOn) {
        turnOnHeating();
        isHeatingOn = true;
    } else if (temperature > thresholdTempHigh && isHeatingOn) {
        turnOffHeating();
        isHeatingOn = false;
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" | Heating State: ");
    Serial.println(isHeatingOn ? "On" : "Off");

    delay(2000);
}

void turnOnHeating() {
    digitalWrite(relayPin, HIGH);
    Serial.println("Heating turned ON");
}

void turnOffHeating() {
    digitalWrite(relayPin, LOW);
    Serial.println("Heating turned OFF");
}

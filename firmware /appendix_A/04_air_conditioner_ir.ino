// Додаток А, стор. 90–92.
// Керування кондиціонером через IR LED та DHT11/DHT22.
// NEC-коди в дипломі прямо позначені як приклади — їх потрібно замінити
// на коди конкретної моделі кондиціонера.

#include <IRremote.h>
#include <DHT.h>

const int irPin = 3;
const int dhtPin = 2;

#define DHTTYPE DHT11
DHT dht(dhtPin, DHTTYPE);

IRsend irsend;

const float thresholdTemp = 25.0;
bool isAcOn = false;

void setup() {
    pinMode(irPin, OUTPUT);
    dht.begin();
    Serial.begin(9600);
}

void loop() {
    float temperature = dht.readTemperature();

    if (temperature > thresholdTemp && !isAcOn) {
        turnOnAC();
        isAcOn = true;
    } else if (temperature <= thresholdTemp && isAcOn) {
        turnOffAC();
        isAcOn = false;
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" | AC State: ");
    Serial.println(isAcOn ? "On" : "Off");

    delay(2000);
}

void turnOnAC() {
    // Приклад коду; замінити на код конкретного кондиціонера.
    irsend.sendNEC(0x20DF10EF, 32);
    Serial.println("AC turned ON");
}

void turnOffAC() {
    // Приклад коду; замінити на код конкретного кондиціонера.
    irsend.sendNEC(0x20DF906F, 32);
    Serial.println("AC turned OFF");
}

// Витяг з розділу 3.1.1, стор. 58–60.
// Контролер світла: фоторезистор, реле, кнопка, індикатори режиму.
// Увага: у вихідному фрагменті ручне перемикання кнопкою має логічну
// неоднозначність: одна кнопка одночасно перемикає режим і стан світла.

const int lightSensorPin = A1; // Пін фоторезистора
const int lightRelayPin = 6;   // Пін реле для світла
const int lightButtonPin = 9;  // Кнопка для режиму
const int ledAuto = 10;        // Зелений LED
const int ledManual = 11;      // Червоний LED

bool manualMode = false;
bool lightState = false;
const int lightThreshold = 500;

void setup() {
    pinMode(lightRelayPin, OUTPUT);
    pinMode(lightButtonPin, INPUT_PULLUP);
    pinMode(ledAuto, OUTPUT);
    pinMode(ledManual, OUTPUT);
    digitalWrite(lightRelayPin, LOW);
}

void loop() {
    int lightLevel = analogRead(lightSensorPin);

    if (digitalRead(lightButtonPin) == LOW) {
        manualMode = !manualMode;
        delay(500); // Антидребезг
    }

    if (manualMode) {
        digitalWrite(ledAuto, LOW);
        digitalWrite(ledManual, HIGH);

        if (digitalRead(lightButtonPin) == LOW) {
            lightState = !lightState;
            delay(500); // Антидребезг
        }
    } else {
        digitalWrite(ledAuto, HIGH);
        digitalWrite(ledManual, LOW);

        if (lightLevel < lightThreshold) {
            lightState = true;
        } else {
            lightState = false;
        }
    }

    digitalWrite(lightRelayPin, lightState ? HIGH : LOW);
    delay(100);
}

// Додаток А, стор. 86–87.
// Контролер світла з PIR-датчиком руху, кнопкою ручного керування та реле.
// У вихідному фрагменті передбачено вимкнення після відсутності руху,
// але таймер цього вимкнення залишено як коментар/майбутнє доповнення.

const int relayPin = 8;
const int pirPin = 2;
const int buttonPin = 3;

bool isLightOn = false;
bool lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup() {
    pinMode(relayPin, OUTPUT);
    pinMode(pirPin, INPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    digitalWrite(relayPin, LOW);
    Serial.begin(9600);
}

void loop() {
    int pirState = digitalRead(pirPin);
    int reading = digitalRead(buttonPin);

    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (reading == LOW) {
            isLightOn = !isLightOn;
            digitalWrite(relayPin, isLightOn ? HIGH : LOW);
        }
    }
    lastButtonState = reading;

    if (pirState == HIGH) {
        isLightOn = true;
        digitalWrite(relayPin, HIGH);
    }

    Serial.print("PIR State: ");
    Serial.print(pirState);
    Serial.print(" | Light State: ");
    Serial.println(isLightOn);
}

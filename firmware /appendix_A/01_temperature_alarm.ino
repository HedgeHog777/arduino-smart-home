// Додаток А, стор. 85–86.
// Простий температурний сигналізатор: analogRead(A0), buzzer, Serial.
// У тексті диплома поріг задано як 103 °C; це значення збережено.

const int temperaturePin = A0;
const int buzzerPin = 8;
const float temperatureThreshold = 103.0;

void setup() {
    pinMode(buzzerPin, OUTPUT);
    Serial.begin(9600);
}

void loop() {
    float temperature = analogRead(temperaturePin) * 0.48828125;

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    if (temperature > temperatureThreshold) {
        digitalWrite(buzzerPin, HIGH);
    } else {
        digitalWrite(buzzerPin, LOW);
    }

    delay(1000);
}

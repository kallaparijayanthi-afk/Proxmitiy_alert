// Proximity alert: HC-SR04 ultrasonic sensor drives an LED (Arduino Uno)

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int LED_PIN = 7;

const unsigned long READ_INTERVAL_MS = 200;  // 5 readings per second
const float ON_BELOW_CM = 20.0;              // LED turns on below this
const float OFF_ABOVE_CM = 25.0;             // and off only above this

unsigned long lastRead = 0;
bool ledOn = false;

// Returns distance in cm, or -1 if no echo came back
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);  // 30 ms timeout
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;  // sound: 0.0343 cm/us, there and back
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastRead < READ_INTERVAL_MS) return;
  lastRead = millis();

  float cm = readDistanceCm();

  if (cm < 0) {
    ledOn = false;
  } else if (cm < ON_BELOW_CM) {
    ledOn = true;
  } else if (cm > OFF_ABOVE_CM) {
    ledOn = false;
  }
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  if (cm < 0) {
    Serial.println("No echo");
  } else {
    Serial.print("Distance: ");
    Serial.print(cm, 1);
    Serial.print(" cm  LED: ");
    Serial.println(ledOn ? "ON" : "OFF");
  }
}

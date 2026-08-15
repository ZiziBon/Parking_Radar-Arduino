const int LED_PINS[10] = {13, 12, 11, 10, 9, 8, 7, 6, 5, 4};
const int TRIG_PIN = 3;
const int ECHO_PIN = 2;

const int RGB_R = A0;
const int RGB_G = A1;
const int RGB_B = A2;

const int BUZZER_PIN = A3;

const float MAX_DISTANCE = 50.0;
const float MIN_DISTANCE = 5.0;

void setup() {
  for (int i = 0; i < 10; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(RGB_R, OUTPUT);
  pinMode(RGB_G, OUTPUT);
  pinMode(RGB_B, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  float distance = duration * 0.0343 / 2.0;

  if (distance <= 0 || distance > MAX_DISTANCE) {
    updateSystem(0, 0, 0, 0, 0);
    delay(100);
    return;
  }

  if (distance < MIN_DISTANCE) distance = MIN_DISTANCE;

  int ledsToLight = map(distance, MIN_DISTANCE, MAX_DISTANCE, 10, 1);

  float factor = (distance - MIN_DISTANCE) / (MAX_DISTANCE - MIN_DISTANCE); 

  int redVal = 0;
  int greenVal = 0;
  int buzzerFreq = 0;

  if (factor > 0.5) {
    float localFactor = (factor - 0.5) * 2.0;
    redVal = 255 * (1.0 - localFactor);
    greenVal = 255;
  } else {
    float localFactor = factor * 2.0;
    redVal = 255;
    greenVal = 255 * localFactor;
  }

  buzzerFreq = map(distance, MIN_DISTANCE, MAX_DISTANCE, 2500, 300);

  updateSystem(ledsToLight, redVal, greenVal, 0, buzzerFreq);

  delay(50);
}

void updateSystem(int leds, int r, int g, int b, int freq) {
  for (int i = 0; i < 10; i++) {
    digitalWrite(LED_PINS[i], i < leds ? HIGH : LOW);
  }

  analogWrite(RGB_R, r);
  analogWrite(RGB_G, g);
  analogWrite(RGB_B, b);

  if (freq > 0) {
    tone(BUZZER_PIN, freq);
  } else {
    noTone(BUZZER_PIN);
  }
}
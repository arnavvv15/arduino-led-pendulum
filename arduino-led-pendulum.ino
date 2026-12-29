// Arduino LED pendulum with buzzer
// Light swings back and forth across four LEDs, with a beep on every beat.
// Timing uses millis() instead of delay(), so loop() never stops to wait.

const int LED_PINS[] = {6, 7, 8, 9};
const int LED_COUNT = 4;
const int BUZZER_PIN = 10;

const unsigned long BPM = 120;                    // beats per minute
const unsigned long BEAT_MS = 60000UL / BPM;      // time between beats
const unsigned long FLASH_MS = 100;               // how long each LED stays on
const unsigned int BEEP_HZ = 1000;

int position = 0;                 // which LED is next
int step = 1;                     // +1 moves right, -1 moves left
int litPin = -1;                  // LED that is on now, or -1 if none
unsigned long lastBeat = 0;

void setup() {
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
  pinMode(BUZZER_PIN, OUTPUT);
  lastBeat = millis();
}

void loop() {
  unsigned long now = millis();

  // Turn the LED off once its flash is over.
  if (litPin != -1 && now - lastBeat >= FLASH_MS) {
    digitalWrite(litPin, LOW);
    litPin = -1;
  }

  // Start the next beat.
  if (now - lastBeat >= BEAT_MS) {
    lastBeat += BEAT_MS;          // add the interval so small delays don't build up
    beat();
  }
}

// Flash one LED, beep, then choose the next LED.
void beat() {
  litPin = LED_PINS[position];
  digitalWrite(litPin, HIGH);
  tone(BUZZER_PIN, BEEP_HZ, FLASH_MS);

  // Reverse direction at either end.
  if (position + step < 0 || position + step >= LED_COUNT) {
    step = -step;
  }
  position += step;
}

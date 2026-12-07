const int fastLedPin = 2;       // Fast task pin (200 ms)
const int slowLedPin = 4;       // Slow task pin (1000 ms)

const unsigned long fastIntervalMs = 200;
const unsigned long slowIntervalMs = 1000;

unsigned long lastFastTime = 0;
unsigned long lastSlowTime = 0;

volatile bool timerTickFlag = false;
unsigned long tickCount = 0;

#if defined(ESP32)
hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR onTimerISR() {
  portENTER_CRITICAL_ISR(&timerMux);
  timerTickFlag = true;
  tickCount++;
  portEXIT_CRITICAL_ISR(&timerMux);
}
#endif

bool fastState = false;
bool slowState = false;

void setup() {
  Serial.begin(115200);
  pinMode(fastLedPin, OUTPUT);
  pinMode(slowLedPin, OUTPUT);

#if defined(ESP32)
  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimerISR, true);
  timerAlarmWrite(timer, 1000, true);
  timerAlarmEnable(timer);
#endif
}

void loop() {
  unsigned long now = millis();

#if defined(ESP32)
  if (timerTickFlag) {
    portENTER_CRITICAL(&timerMux);
    timerTickFlag = false;
    portEXIT_CRITICAL(&timerMux);
  }
#endif

  // Task 1: Har 200 ms mein chalega (bina block kiye)
  if (now - lastFastTime >= fastIntervalMs) {
    lastFastTime = now;
    fastState = !fastState;
    digitalWrite(fastLedPin, fastState);
  }

  // Task 2: Har 1000 ms mein chalega (bina block kiye)
  if (now - lastSlowTime >= slowIntervalMs) {
    lastSlowTime = now;
    slowState = !slowState;
    digitalWrite(slowLedPin, slowState);

    Serial.print("Slow task executed at ");
    Serial.print(now);
    Serial.print(" ms | Timer ISR ticks: ");
    Serial.println(tickCount);
  }
}

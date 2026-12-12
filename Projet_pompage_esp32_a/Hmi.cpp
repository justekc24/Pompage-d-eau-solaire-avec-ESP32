#include "Hmi.h"
#include "Config.h"

static const uint8_t BTN_PINS[3] = {Cfg::PIN_BTN_MODE, Cfg::PIN_BTN_START, Cfg::PIN_BTN_STOP};
static const uint8_t LED_PINS[3] = {Cfg::PIN_LED_AUTO, Cfg::PIN_LED_PUMP, Cfg::PIN_LED_WIFI};

void Hmi::begin() {
  pinMode(Cfg::PIN_BUZZER, OUTPUT);
  setBuzzerRaw(false);

  for (int i = 0; i < 3; i++) {
    pinMode(BTN_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  delay(10);
  for (int i = 0; i < 3; i++) _stable[i] = _last[i] = digitalRead(BTN_PINS[i]);
}

bool Hmi::modeSwitchClosed() const { return _stable[0] == LOW; }

void Hmi::update() {
  unsigned long now = millis();

  for (int i = 0; i < 3; i++) {
    int reading = digitalRead(BTN_PINS[i]);
    if (reading != _last[i]) {
      _lastChange[i] = now;
      _last[i] = reading;
    }
    if (now - _lastChange[i] >= Cfg::DEBOUNCE_MS && reading != _stable[i]) {
      _stable[i] = reading;
      if (i == 0) {
        _events.modeToggled = true;          // Auto-maintien : chaque changement de position
      } else if (reading == LOW) {           // Poussoirs : a l'appui seulement
        if (i == 1) _events.startPressed = true;
        else        _events.stopPressed  = true;
      }
    }
  }

  if (_buzzerOn && now - _buzzerStart >= _buzzerDuration) setBuzzerRaw(false);
}

HmiEvents Hmi::pollEvents() {
  HmiEvents e = _events;
  _events = HmiEvents();
  return e;
}

void Hmi::setLed(Led led, bool on) {
  digitalWrite(LED_PINS[(uint8_t)led], on ? HIGH : LOW);
}

void Hmi::setBuzzerRaw(bool on) {
  _buzzerOn = on;
  digitalWrite(Cfg::PIN_BUZZER, (on == Cfg::BUZZER_ACTIVE_HIGH) ? HIGH : LOW);
}

void Hmi::beep(unsigned long durationMs) {
  setBuzzerRaw(true);
  _buzzerStart = millis();
  _buzzerDuration = durationMs;
}

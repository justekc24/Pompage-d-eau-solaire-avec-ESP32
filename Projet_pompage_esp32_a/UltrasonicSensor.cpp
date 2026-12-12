#include "UltrasonicSensor.h"
#include "Config.h"
#include "driver/gpio.h"
#include "esp_timer.h"

// Vitesse du son 0.0343 cm/us, aller-retour -> /2
static const float CM_PER_US = 0.0343f / 2.0f;
// Delai max entre le trigger et la fin de l'echo (latence du module + largeur d'echo)
static const uint32_t WAIT_TIMEOUT_US = Cfg::US_ECHO_TIMEOUT_US + 4000UL;

void UltrasonicSensor::begin(uint8_t trigPin, uint8_t echoPin) {
  _trigPin = trigPin;
  _echoPin = echoPin;
  pinMode(_trigPin, OUTPUT);
  pinMode(_echoPin, INPUT);
  digitalWrite(_trigPin, LOW);

  // Table pourcentage indexee 
  const float span = Cfg::TANK_EMPTY_DIST_CM - Cfg::TANK_FULL_DIST_CM;
  for (int cm = 0; cm < LUT_SIZE; cm++) {
    float pct = (span > 0.0f) ? ((Cfg::TANK_EMPTY_DIST_CM - cm) / span) * 100.0f : 0.0f;
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 100.0f) pct = 100.0f;
    _pctLut[cm] = (uint8_t)(pct + 0.5f);
  }
  for (int i = 0; i < RING_SIZE; i++) _ring[i] = 0.0f;

  attachInterruptArg(digitalPinToInterrupt(_echoPin), isrEcho, this, CHANGE);
  _lastTrigMs = millis();
}

// ISR : horodate le front montant puis le front descendant de l'echo
void IRAM_ATTR UltrasonicSensor::isrEcho(void* arg) {
  UltrasonicSensor* s = static_cast<UltrasonicSensor*>(arg);
  uint32_t t = (uint32_t)esp_timer_get_time();
  if (gpio_get_level((gpio_num_t)s->_echoPin)) {
    s->_tRise = t;
    s->_echoStarted = true;
  } else if (s->_echoStarted) {
    s->_tFall = t;
    s->_echoDone = true;
  }
}

void UltrasonicSensor::trigger() {
  _echoStarted = false;
  _echoDone = false;
  digitalWrite(_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(_trigPin, LOW);
  _trigUs = micros();
  _lastTrigMs = millis();
  _state = WAITING;
}

void UltrasonicSensor::update() {
  if (_state == IDLE) {
    if (millis() - _lastTrigMs >= Cfg::US_MEASURE_PERIOD_MS) trigger();
    return;
  }

  // WAITING
  if (_echoDone) {
    uint32_t dur = _tFall - _tRise;
    _state = IDLE;
    if (dur == 0 || dur > Cfg::US_ECHO_TIMEOUT_US * 2) onFailure();
    else onEcho(dur);
  } else if (micros() - _trigUs > WAIT_TIMEOUT_US) {
    _state = IDLE;
    onFailure();
  }
}

void UltrasonicSensor::onEcho(uint32_t durationUs) {
  float d = durationUs * CM_PER_US;
  if (d < Cfg::US_MIN_CM || d > Cfg::US_MAX_CM) {
    onFailure();
    return;
  }
  _failCount = 0;

  // Buffer circulaire indexe par masque
  _ring[_head] = d;
  _head = (_head + 1) & RING_MASK;
  if (_count < MEDIAN_N) _count++;

  // Mediane des n dernieres valeurs (elimine les echos parasites isoles)
  float tmp[MEDIAN_N];
  for (uint8_t i = 0; i < _count; i++) tmp[i] = _ring[(_head - 1 - i) & RING_MASK];
  for (uint8_t i = 1; i < _count; i++) {        // tri par insertion (n <= 5)
    float v = tmp[i];
    int j = i - 1;
    while (j >= 0 && tmp[j] > v) { tmp[j + 1] = tmp[j]; j--; }
    tmp[j + 1] = v;
  }
  float med = tmp[_count / 2];

  _distance = (_distance < 0.0f)
                ? med
                : (Cfg::US_EMA_ALPHA * med + (1.0f - Cfg::US_EMA_ALPHA) * _distance);
}


//----- mesure invalide : le pilote de pompe s'arrete en securite, {le filtre repart de zero au retour du capteur}
void UltrasonicSensor::onFailure() {
  if (_failCount < Cfg::US_FAIL_LIMIT) _failCount++;
  if (_failCount >= Cfg::US_FAIL_LIMIT) {
    _distance = -1.0f;                           
    _count = 0;                                 
  }
}

bool UltrasonicSensor::failed() const { return _failCount >= Cfg::US_FAIL_LIMIT; }

uint8_t UltrasonicSensor::levelPct() const {
  if (_distance < 0.0f) return 0;
  int idx = (int)(_distance + 0.5f);
  if (idx > LUT_SIZE - 1) idx = LUT_SIZE - 1;
  return _pctLut[idx];
}

bool UltrasonicSensor::tankEmpty() const {
  return _distance >= 0.0f && _distance >= Cfg::DIST_EMPTY_START_CM;
}

bool UltrasonicSensor::tankFull() const {
  return _distance >= 0.0f && _distance <= Cfg::DIST_FULL_STOP_CM;
}

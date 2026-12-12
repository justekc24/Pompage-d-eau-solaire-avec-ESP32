#include "PumpController.h"
#include "Config.h"

PumpController::PumpController(StatsStorage& stats, UltrasonicSensor& us, Hmi& hmi)
    : _stats(stats), _us(us), _hmi(hmi) {}

// ---------------------------------------------------------------------
//  Initialisation
// ---------------------------------------------------------------------
void PumpController::writeRelay(bool on) {
  digitalWrite(Cfg::PIN_RELAY, (on != Cfg::RELAY_ACTIVE_LOW) ? HIGH : LOW);
}

void PumpController::initRelay() {
  pinMode(Cfg::PIN_RELAY, OUTPUT);
  writeRelay(false);
}

void PumpController::begin(bool autoMode) {
  _auto = autoMode;

  analogReadResolution(12);
  analogSetPinAttenuation(Cfg::PIN_VOLTAGE, ADC_11db);

  _inaOk = _ina.begin();
  if (!_inaOk) Serial.println("ERREUR : INA219 introuvable, pompe bloquee");
  if (thresholdTooHigh()) Serial.println("ATTENTION : seuil de courant non mesurable avec ce shunt");

  _lastCurrentMs = millis();
  syncLeds();
}

// ---------------------------------------------------------------------
//  Mesures electriques
// ---------------------------------------------------------------------
float PumpController::maxMeasurableA() { return 0.32f / Cfg::SHUNT_OHMS; }  // INA219 : +/-320 mV

bool PumpController::thresholdTooHigh() const {
  return Cfg::NOMINAL_CURRENT_A >= 0.98f * maxMeasurableA();
}

float PumpController::readBatteryVoltageV() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(Cfg::PIN_VOLTAGE);
  return (sum / 16.0f) / 4095.0f * 3.3f * Cfg::VOLTAGE_DIVIDER_RATIO;
}

void PumpController::sampleCurrent() {
  unsigned long now = millis();
  unsigned long dtMs = now - _lastCurrentMs;
  if (dtMs < Cfg::CURRENT_SAMPLE_MS) return;
  _lastCurrentMs = now;
  if (!_inaOk) return;

  float amps = fabsf(_ina.getShuntVoltage_mV()) / 1000.0f / Cfg::SHUNT_OHMS;
  float busV = _ina.getBusVoltage_V();
  float watts = amps * (busV > 2.0f ? busV : _batteryV);

  _sumA += amps;
  _sumW += watts;
  _nSamples++;

  if (!_running) return;

  _stats.addElectric(dtMs / 1000.0, amps, watts);

  if (now - _startMs < Cfg::INRUSH_IGNORE_MS) return;

  // Une mesure saturee est aussi consideree comme une surintensite
  if (amps > Cfg::NOMINAL_CURRENT_A || amps >= 0.98f * maxMeasurableA()) {
    if (++_overCount >= Cfg::OVERCURRENT_SAMPLES) {
      _trip = true;
      _tripA = amps;
      setPump(false);
      _hmi.beep(1000);
    }
  } else {
    _overCount = 0;
  }
}

// ---------------------------------------------------------------------
//  Logique 1 s : moyennes + niveau
// ---------------------------------------------------------------------
void PumpController::tick1s() {
  if (_nSamples > 0) {
    _currentA = _sumA / _nSamples;
    _powerW = _sumW / _nSamples;
    _sumA = _sumW = 0.0f;
    _nSamples = 0;
  }

  _batteryV = readBatteryVoltageV();

  // Capteur muet / pas de mesure valide : on arrete par securite
  if (!_us.valid()) {
    if (_running) setPump(false);
    return;
  }

  if (_auto) {
    if (!_running && !_trip && !_dry && _us.tankEmpty()) setPump(true);
    else if (_running && _us.tankFull())        setPump(false);
  } else {
    // Manuel : arret automatique des que le reservoir est plein
    if (_running && _us.tankFull()) setPump(false);
  }
}

bool PumpController::notifStart() const {
  return !_auto && _us.valid() && !_running && _us.tankEmpty();
}

bool PumpController::notifStop() const {
  return !_auto && _us.valid() && _running && _us.tankFull();
}

// ---------------------------------------------------------------------
//  Commandes
// ---------------------------------------------------------------------
void PumpController::syncLeds() {
  _hmi.setLed(Led::Auto, _auto);
  _hmi.setLed(Led::Pump, _running);
}

void PumpController::setPump(bool on) {
  // Pas de demarrage apres un defaut, ni sans capteur de courant
  if (on && (_trip || _dry || !_inaOk)) on = false;

  bool was = _running;
  if (on && !_running) {
    _startMs = millis();
    _overCount = 0;
  }
  _running = on;
  writeRelay(on);
  syncLeds();
  if (was && !on) _stats.save();
}

void PumpController::forceStop() { setPump(false); }

void PumpController::resetTrip() {
  _dry = false ;
  _trip = false;
  _overCount = 0;
  _hmi.beep(100);
}

void PumpController::toggleMode() {
  _auto = !_auto;
  if (!_auto) setPump(false);      // Passage en manuel : pompe au repos
  _hmi.beep(80);
  syncLeds();
}

// Demarrer / Arreter : sans effet en mode auto
void PumpController::commandStart() {
  if (_auto || _trip ||_dry ) return;
  _hmi.beep(80);
  setPump(true);
}

void PumpController::commandStop() {
  if (_auto ) return;
   if (_trip || _dry) {                     // En manuel, Arreter acquitte aussi le defaut
    resetTrip();
    return;
  }
  _hmi.beep(80);
  setPump(false);
}

//  Gestion de l'arêt de la pompe après manque d'eau a pomper

void PumpController::dryRunTrip() { 
  _dry = true; setPump(false);
 _hmi.beep(1000); }

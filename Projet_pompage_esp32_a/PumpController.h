#pragma once
// =====================================================================
//  PumpController : relais + mesure courant (INA219) + tension batterie
//  + protection surintensite + logique Auto / Manuel
// =====================================================================
#include <Arduino.h>
#include <Adafruit_INA219.h>
#include "Hmi.h"
#include "UltrasonicSensor.h"
#include "StatsStorage.h"

class PumpController {
public:
  PumpController(StatsStorage& stats, UltrasonicSensor& us, Hmi& hmi);

  void initRelay();                  
  void begin(bool autoMode);         

  void sampleCurrent();              
  void tick1s();                     
  //gestion de la coupure en manque d'au a pomper 
  void dryRunTrip(); 
  bool dryTrip() const { return _dry; }

  // Commandes (boutons physiques ou page web)
  void toggleMode();
  void commandStart();
  void commandStop();
  void resetTrip();
  void forceStop();                  // Arret immediat (ex. avant une mise a jour OTA)

  // Etat
  bool  autoMode() const { return _auto; }
  bool  running()  const { return _running; }
  bool  trip()     const { return _trip; }
  bool  inaOk()    const { return _inaOk; }
  float tripCurrentA() const { return _tripA; }
  float currentA() const { return _currentA; }
  float powerW()   const { return _powerW; }
  float batteryV() const { return _batteryV; }
  bool  thresholdTooHigh() const;

  // Notifications pour l'interface (mode manuel uniquement)
  bool notifStart() const;
  bool notifStop()  const;

private:
  void setPump(bool on);
  void writeRelay(bool on);
  void syncLeds();
  float readBatteryVoltageV();
  static float maxMeasurableA();

  StatsStorage&     _stats;
  UltrasonicSensor& _us;
  Hmi&              _hmi;
  Adafruit_INA219   _ina;

  bool  _inaOk = false;
  bool  _auto = true;
  bool  _running = false;
  bool  _trip = false;
  float _tripA = 0.0f;
  int   _overCount = 0;

  float _currentA = 0.0f, _powerW = 0.0f, _batteryV = 0.0f;
  float _sumA = 0.0f, _sumW = 0.0f;
  int   _nSamples = 0;

  unsigned long _startMs = 0;
  unsigned long _lastCurrentMs = 0;
  //geston de la coupure après manque d'au a pomper 
  bool _dry = false;
};

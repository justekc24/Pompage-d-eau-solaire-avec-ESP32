#pragma once
// =====================================================================
//  UltrasonicSensor : AJ-SR04M NON BLOQUANT
//
//  Optimisations :
//   - Mesure de l'echo par interruption (CHANGE) : plus de pulseIn()
//     qui bloquait loop() jusqu'a 8 ms (donc le serveur web, les boutons...)
//   - Machine a etats IDLE -> WAITING pilotee par update()
//   - Buffer circulaire indexe par masque (& MASK, sans modulo ni division)
//     + filtre median sur les 5 dernieres mesures + lissage EMA
//   - Table de pourcentage pre-calculee et indexee par centimetre (LUT) :
//     le niveau en % est un simple acces memoire, sans calcul flottant
// =====================================================================
#include <Arduino.h>

class UltrasonicSensor {
public:
  void begin(uint8_t trigPin, uint8_t echoPin);
  void update();                                   

  float   distanceCm() const { return _distance; } // -1 si pas de mesure valide
  bool    valid()  const { return _distance >= 0.0f; }
  bool    failed() const;                          // capteur muet (trop d'echecs de suite)
  uint8_t levelPct() const;                        // 0..100 via la table indexee

  bool tankEmpty() const;                          
  bool tankFull()  const;                         

private:
  enum State : uint8_t { IDLE, WAITING };
  enum : uint16_t { RING_SIZE = 8, RING_MASK = 7, MEDIAN_N = 5, LUT_SIZE = 451 };

  static void IRAM_ATTR isrEcho(void* arg);
  void trigger();
  void onEcho(uint32_t durationUs);
  void onFailure();

  uint8_t _trigPin = 0, _echoPin = 0;
  State   _state = IDLE;
  unsigned long _lastTrigMs = 0;
  uint32_t _trigUs = 0;

  volatile uint32_t _tRise = 0;
  volatile uint32_t _tFall = 0;
  volatile bool _echoStarted = false;
  volatile bool _echoDone = false;

  float   _ring[RING_SIZE];
  uint8_t _head = 0;
  uint8_t _count = 0;
  float   _distance = -1.0f;
  int     _failCount = 0;

  uint8_t _pctLut[LUT_SIZE];                       // index = distance en cm entier
};

#pragma once
// =====================================================================
//  FlowMeter : debitmetre a impulsions (comptage par interruption)
// =====================================================================
#include <Arduino.h>

class FlowMeter {
public:
  void begin(uint8_t pin);

  uint32_t update(unsigned long dtMs);

  float flowLpm() const { return _lpm; }       
  float liters()  const { return _liters; }    // volume ecoule depuis le dernier update()
//-----------------Pour la mise à jour en manque deau a pomper 
  uint32_t totalPulses() const {return _total;}

private:
  static void IRAM_ATTR isr();
  static volatile uint32_t _pulses;

  float _lpm = 0.0f;
  float _liters = 0.0f;

  //----gestion de manque d'eau a pomper 
  static volatile uint32_t _total ;
};

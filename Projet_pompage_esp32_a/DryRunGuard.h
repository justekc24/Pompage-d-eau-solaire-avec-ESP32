#pragma once
// =====================================================================
//  DryRunGuard : protection marche a sec
//  Si 2 s apres le demarrage de la pompe le debitmetre n'a compte aucune
//  (ou pas assez d') impulsion, la pompe est coupee et le defaut est verrouille.
//  Le defaut s'acquitte comme la surintensite (bouton web "Acquitter" ou Stop en manuel).
// =====================================================================
#include <Arduino.h>
#include "PumpController.h"
#include "FlowMeter.h"

class DryRunGuard {
public:
  DryRunGuard(PumpController& pump, FlowMeter& flow);
  void update();                        // a appeler a chaque tour de loop()
  bool tripped() const { return _pump.dryTrip(); }

private:
  PumpController& _pump;
  FlowMeter&      _flow;

  bool          _wasRunning = false;
  bool          _verified   = false;    // true des que de l'eau a ete vue apres le demarrage
  unsigned long _startMs    = 0;
  uint32_t      _startPulses = 0;
};

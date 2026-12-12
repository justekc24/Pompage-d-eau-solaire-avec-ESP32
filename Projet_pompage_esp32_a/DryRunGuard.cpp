#include "DryRunGuard.h"
#include "Config.h"

DryRunGuard::DryRunGuard(PumpController& pump, FlowMeter& flow)
    : _pump(pump), _flow(flow) {}

void DryRunGuard::update() {
  const bool running = _pump.running();

  // Front montant : la pompe vient de demarrer -> on arme la surveillance
  if (running && !_wasRunning) {
    _startMs     = millis();
    _startPulses = _flow.totalPulses();
    _verified    = false;
  }
  _wasRunning = running;

  if (!running || _verified) return;

  // Impulsions comptees depuis le demarrage (compteur continu, independant du tick 1 s)
  const uint32_t got = _flow.totalPulses() - _startPulses;
  if (got >= Cfg::DRY_MIN_PULSES) {         // de l'eau circule : OK jusqu'au prochain demarrage
    _verified = true;
    return;
  }

  if (millis() - _startMs >= Cfg::DRY_CHECK_DELAY_MS) {
    _pump.dryRunTrip();                     // coupe + verrouille + buzzer
  }
}

#include "FlowMeter.h"
#include "Config.h"

volatile uint32_t FlowMeter::_pulses = 0;
volatile uint32_t FlowMeter::_total  = 0;

static const float LITERS_PER_PULSE = 1.0f / Cfg::PULSES_PER_LITER;

void IRAM_ATTR FlowMeter::isr() { _pulses++; _total++; }

void FlowMeter::begin(uint8_t pin) {
  pinMode(pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pin), isr, RISING);
}

uint32_t FlowMeter::update(unsigned long dtMs) {
  noInterrupts();
  uint32_t p = _pulses;
  _pulses = 0;
  interrupts();

  _liters = p * LITERS_PER_PULSE;
  _lpm = (dtMs > 0) ? (_liters * 60000.0f / (float)dtMs) : 0.0f;
  return p;
}
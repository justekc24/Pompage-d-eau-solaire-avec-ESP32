#pragma once
// =====================================================================
//  LcdDisplay : LCD 20x4 I2C
//  Optimisation : une ligne n'est reecrite sur le bus I2C que si son
//  contenu a change (cache de 4 lignes), et pas de String (pas de heap).
// =====================================================================
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

struct LcdView {
  float batteryV = 0, flowLpm = 0, totalL = 0, currentA = 0, powerW = 0;
  int   levelPct = 0;
  bool  autoMode = true, pumpRunning = false, trip = false;
};

class LcdDisplay {
public:
  LcdDisplay();
  void begin();
  void clearScreen();
  void update(const LcdView& v);

private:
  void line(uint8_t row, const char* text);

  LiquidCrystal_I2C _lcd;
  char _cache[4][21];
};

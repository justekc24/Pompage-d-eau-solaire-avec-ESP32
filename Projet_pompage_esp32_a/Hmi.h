#pragma once
// =====================================================================
//  Hmi : interface physique = boutons (anti-rebond) + LEDs + buzzer
//  Les LEDs sont partagees : chaque module appelle setLed(...)
// =====================================================================
#include <Arduino.h>

enum class Led : uint8_t { Auto = 0, Pump = 1, Wifi = 2 };

struct HmiEvents {
  bool modeToggled  = false;
  bool startPressed = false;
  bool stopPressed  = false;
};

class Hmi {
public:
  void begin();
  void update();                       // anti-rebond boutons + fin de bip
  HmiEvents pollEvents();              // retourne les evenements puis les efface
  bool modeSwitchClosed() const;       // true = interrupteur Auto enfonce (etat stable)

  void setLed(Led led, bool on);
  void beep(unsigned long durationMs);

private:
  void setBuzzerRaw(bool on);

  int  _stable[3];
  int  _last[3];
  unsigned long _lastChange[3] = {0, 0, 0};
  HmiEvents _events;

  bool _buzzerOn = false;
  unsigned long _buzzerStart = 0;
  unsigned long _buzzerDuration = 0;
};

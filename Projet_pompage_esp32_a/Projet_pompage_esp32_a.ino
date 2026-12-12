// =====================================================================
//  Controle de pompage ESP32 - version POO
//
//  Modules :
//   Config.h            reglages + brochage
//   Hmi                 boutons + LEDs (partagees) + buzzer
//   UltrasonicSensor    AJ-SR04M non bloquant 
//   FlowMeter           debitmetre a impulsions
//   LcdDisplay          LCD 20x4 I2C *
//   StatsStorage        statistiques jours/semaines + flash
//   PumpController      relais + courant INA219 + batterie + logique auto/manuel
//   WebUI / WebPage.h   page web + API JSON
//   OtaUpdater          mise a jour firmware
// =====================================================================
#include <WiFi.h>
#include <Wire.h>

#include "Config.h"
#include "Hmi.h"
#include "UltrasonicSensor.h"
#include "FlowMeter.h"
#include "LcdDisplay.h"
#include "StatsStorage.h"
#include "PumpController.h"
#include "WebUI.h"
#include "OtaUpdater.h"
#include "DryRunGuard.h"

Hmi              hmi;
UltrasonicSensor ultrasonic;
FlowMeter        flowMeter;
LcdDisplay       lcd;
StatsStorage     stats;
PumpController   pump(stats, ultrasonic, hmi);
WebUI            web(stats, pump, ultrasonic, flowMeter);
DryRunGuard dryGuard(pump, flowMeter);
OtaUpdater       ota;

unsigned long lastTickMs = 0;

void setup() {
  pump.initRelay();                 // En premier : relais au repos
  Serial.begin(115200);

  hmi.begin();
  stats.begin();
  flowMeter.begin(Cfg::PIN_FLOW);
  ultrasonic.begin(Cfg::PIN_TRIG, Cfg::PIN_ECHO);

  Wire.begin(Cfg::PIN_SDA, Cfg::PIN_SCL);
  Wire.setClock(Cfg::I2C_CLOCK_HZ);
  lcd.begin();

  pump.begin(hmi.modeSwitchClosed());   // Au demarrage : interrupteur enfonce = AUTO

  bool wifiOk = WiFi.softAP(Cfg::AP_SSID, Cfg::AP_PASS);
  hmi.setLed(Led::Wifi, wifiOk);

  ota.begin(web.server(), []() {        // Avant l'ecriture flash : pompe coupee + stats sauvees
    pump.forceStop();
    stats.save();
  });
  web.begin();

  lastTickMs = millis();
  hmi.beep(120);
  lcd.clearScreen();
}

void loop() {
  web.handle();
  hmi.update();

  HmiEvents ev = hmi.pollEvents();
  if (ev.modeToggled)  pump.toggleMode();
  if (ev.startPressed) pump.commandStart();
  if (ev.stopPressed)  pump.commandStop();

  ultrasonic.update();              // non bloquant
  pump.sampleCurrent();             // 100 ms
  dryGuard.update(); //gestion de coupure après manque d'au a pomper 

  unsigned long now = millis();
  unsigned long dtMs = now - lastTickMs;
  if (dtMs < 1000) return;
  lastTickMs = now;

  // ---- Tache 1 s ----
  uint32_t pulses = flowMeter.update(dtMs);
  stats.addPulses(pulses);
  stats.addWater(flowMeter.liters(), dtMs / 1000.0);

  pump.tick1s();

  LcdView v;
  v.batteryV    = pump.batteryV();
  v.levelPct    = ultrasonic.levelPct();
  v.flowLpm     = flowMeter.flowLpm();
  v.totalL      = stats.totalLiters();
  v.currentA    = pump.currentA();
  v.powerW      = pump.powerW();
  v.autoMode    = pump.autoMode();
  v.pumpRunning = pump.running();
  v.trip        = pump.trip();
  lcd.update(v);

  stats.saveIfDue();
}

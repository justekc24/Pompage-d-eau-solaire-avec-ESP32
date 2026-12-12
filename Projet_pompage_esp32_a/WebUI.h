#pragma once
// =====================================================================
//  WebUI : page web de controle de la pompe + API JSON
//    GET  /              page HTML
//    GET  /api/state     etat en direct (leger)   ;  ?full=1 ajoute jours/semaines
//    POST /api/time      synchro heure navigateur
//    POST /api/control   mode / start / stop / reset_trip
// =====================================================================
#include <Arduino.h>
#include <WebServer.h>
#include "StatsStorage.h"
#include "PumpController.h"
#include "UltrasonicSensor.h"
#include "FlowMeter.h"

class WebUI {
public:
  WebUI(StatsStorage& stats, PumpController& pump, UltrasonicSensor& us, FlowMeter& flow);

  void begin();                    // enregistre les routes et demarre le serveur
  void handle() { _server.handleClient(); }
  WebServer& server() { return _server; }   // pour OtaUpdater

private:
  void handleRoot();
  void handleState();
  void handleTimeSync();
  void handleControl();

  WebServer         _server;
  StatsStorage&     _stats;
  PumpController&   _pump;
  UltrasonicSensor& _us;
  FlowMeter&        _flow;
};

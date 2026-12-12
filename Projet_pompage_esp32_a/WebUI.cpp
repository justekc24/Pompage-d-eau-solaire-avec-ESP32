#include "WebUI.h"
#include "Config.h"
#include "WebPage.h"

static const char* jb(bool b) { return b ? "true" : "false"; }

WebUI::WebUI(StatsStorage& stats, PumpController& pump, UltrasonicSensor& us, FlowMeter& flow)
    : _server(80), _stats(stats), _pump(pump), _us(us), _flow(flow) {}

void WebUI::begin() {
  _server.on("/", [this]() { handleRoot(); });
  _server.on("/api/state", [this]() { handleState(); });
  _server.on("/api/time", HTTP_POST, [this]() { handleTimeSync(); });
  _server.on("/api/control", HTTP_POST, [this]() { handleControl(); });
  _server.begin();
}

void WebUI::handleRoot() { _server.send_P(200, "text/html", INDEX_HTML); }

void WebUI::handleTimeSync() {
  if (_server.hasArg("epoch")) {
    uint32_t ep = (uint32_t)strtoul(_server.arg("epoch").c_str(), nullptr, 10);
    int32_t tz  = _server.hasArg("tz") ? (int32_t)strtol(_server.arg("tz").c_str(), nullptr, 10) : 0;
    _stats.syncBrowserDateTime(ep, tz);
  }
  _server.send(200, "application/json", "{\"ok\":true}");
}

void WebUI::handleControl() {
  String action = _server.arg("action");
  if (action == "mode") _pump.toggleMode();
  else if (action == "start") _pump.commandStart();
  else if (action == "stop") _pump.commandStop();
  else if (action == "reset_trip") _pump.resetTrip();
  else if (action == "reset_history") _stats.resetHistory(_server.arg("total") == "1");

  _server.send(200, "application/json", "{\"ok\":true}");
}

void WebUI::handleState() {
  const SavedData& d = _stats.data();
  const bool full = _server.hasArg("full");

  String j;
  j.reserve(full ? 3500 : 800);
  j += "{\"batteryV\":" + String(_pump.batteryV(), 2);
  j += ",\"totalL\":" + String(_stats.totalLiters(), 2);
  j += ",\"flowLpm\":" + String(_flow.flowLpm(), 2);
  j += ",\"distanceCm\":" + String(_us.distanceCm(), 1);
  j += ",\"levelPct\":" + String(_us.levelPct());
  j += ",\"currentA\":" + String(_pump.currentA(), 3);
  j += ",\"powerW\":" + String(_pump.powerW(), 2);
  j += ",\"nominalA\":" + String(Cfg::NOMINAL_CURRENT_A, 2);
  j += ",\"tripA\":" + String(_pump.tripCurrentA(), 2);
  j += ",\"trip\":" + String(jb(_pump.trip()));
  j += ",\"dry\":" + String(jb(_pump.dryTrip()));
  j += ",\"inaOk\":" + String(jb(_pump.inaOk()));
  j += ",\"badThreshold\":" + String(jb(_pump.thresholdTooHigh()));
  j += ",\"autoMode\":" + String(jb(_pump.autoMode()));
  j += ",\"pumpRunning\":" + String(jb(_pump.running()));
  j += ",\"notifStart\":" + String(jb(_pump.notifStart()));
  j += ",\"notifStop\":" + String(jb(_pump.notifStop()));
  j += ",\"epoch\":" + String(_stats.estimatedEpoch());
  j += ",\"tzOffset\":" + String(d.tzOffsetSec);
  j += ",\"week\":" + String(d.weekNumber);
  j += ",\"dayIdx\":" + String(d.currentDayIdx);
  j += ",\"daysCount\":" + String(d.daysLoggedInWeek);

  if (full) {   // historique : uniquement a la demande (allege le rafraichissement toutes les 2 s)
    j += ",\"days\":[";
    for (int i = 0; i < 7; i++) {
      if (i) j += ",";
      j += StatsStorage::statsJson(d.days[i]);
    }
    j += "],\"weeks\":[";
    for (int i = 0; i < NB_WEEKS; i++) {
      if (i) j += ",";
      j += StatsStorage::statsJson(d.weeks[i]);
    }
    j += "]";
  }
  j += "}";
  _server.send(200, "application/json", j);
}

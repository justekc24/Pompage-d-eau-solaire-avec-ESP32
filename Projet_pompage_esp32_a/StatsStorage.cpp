#include "StatsStorage.h"
#include "Config.h"

void StatsStorage::begin() {
  _prefs.begin("pump_sys", false);
  load();
  _lastSaveMs = millis();
}

void StatsStorage::save() {
  _prefs.putBytes("data", &_d, sizeof(_d));
  _lastSaveMs = millis();
}

void StatsStorage::saveIfDue() {
  if (millis() - _lastSaveMs >= Cfg::SAVE_PERIOD_MS) save();
}

void StatsStorage::load() {
  if (_prefs.getBytesLength("data") == sizeof(_d)) {
    _prefs.getBytes("data", &_d, sizeof(_d));
    if (_d.magic == DATA_MAGIC) {
      if (_d.currentDayIdx > 6) _d.currentDayIdx = 0;
      if (_d.daysLoggedInWeek == 0) _d.daysLoggedInWeek = 1;
      if (_d.daysLoggedInWeek > 7) _d.daysLoggedInWeek = 7;
      if (_d.weekNumber == 0) _d.weekNumber = 1;
      return;
    }
  }
  memset(&_d, 0, sizeof(_d));
  _d.magic = DATA_MAGIC;
  _d.weekNumber = 1;
  _d.currentDayIdx = 0;
  _d.daysLoggedInWeek = 1;
  _d.totalPulses = _prefs.getULong("totPulses", 0);
}

// 0 = Lundi .. 6 = Dimanche, depuis un epoch UNIX + decalage local
uint8_t StatsStorage::epochToMonSunIndex(uint32_t epochSec, int32_t tzOffsetSec) {
  int64_t localSec = (int64_t)epochSec + (int64_t)tzOffsetSec;
  int64_t days = localSec / 86400LL;
  if (localSec < 0 && (localSec % 86400LL != 0)) days--;
  return (uint8_t)(((days + 3LL) % 7LL + 7LL) % 7LL);
}

uint32_t StatsStorage::estimatedEpoch() const {
  if (_d.lastEpochSec == 0) return 0;
  return _d.lastEpochSec + (uint32_t)((millis() - _lastEpochSyncMs) / 1000UL);
}

void StatsStorage::rotateToNewWeek() {
  for (int i = NB_WEEKS - 1; i > 0; i--) _d.weeks[i] = _d.weeks[i - 1];
  memset(&_d.weeks[0], 0, sizeof(Stats));
  memset(_d.days, 0, sizeof(_d.days));
  _d.daysLoggedInWeek = 1;
  _d.weekNumber++;
}

void StatsStorage::syncBrowserDateTime(uint32_t browserEpochSec, int32_t tzOffsetSec) {
  if (browserEpochSec < 1700000000UL) return;

  uint8_t newDayIdx = epochToMonSunIndex(browserEpochSec, tzOffsetSec);
  _d.tzOffsetSec = tzOffsetSec;

  if (_d.lastEpochSec == 0) {
    _d.currentDayIdx = newDayIdx;
    _d.daysLoggedInWeek = 1;
  } else {
    uint32_t prevLocalDay = (uint32_t)(((int64_t)_d.lastEpochSec + _d.tzOffsetSec) / 86400LL);
    uint32_t newLocalDay  = (uint32_t)(((int64_t)browserEpochSec + tzOffsetSec) / 86400LL);

    if (newLocalDay > prevLocalDay) {
      uint32_t dayDiff = newLocalDay - prevLocalDay;
      for (uint32_t k = 0; k < dayDiff; k++) {
        uint8_t nextIdx = (_d.currentDayIdx + 1) % 7;
        if (nextIdx == 0 && _d.daysLoggedInWeek >= 1) {
          rotateToNewWeek();
        } else {
          memset(&_d.days[nextIdx], 0, sizeof(Stats));
          if (_d.daysLoggedInWeek < 7) _d.daysLoggedInWeek++;
        }
        _d.currentDayIdx = nextIdx;
      }
    } else if (newLocalDay < prevLocalDay) {
      _d.currentDayIdx = newDayIdx;
    }
  }

  _d.lastEpochSec = browserEpochSec;
  _lastEpochSyncMs = millis();
  save();
}

static void addElectricTo(Stats& s, double dt, double amps, double watts) {
  s.runSec += dt;
  s.ampSec += amps * dt;
  s.energyWh += watts * dt / 3600.0;
  if (amps > s.maxA) s.maxA = amps;
  if (watts > s.maxW) s.maxW = watts;
}

static void addWaterTo(Stats& s, double liters, double dt) {
  if (liters <= 0) return;
  s.volumeL += liters;
  s.flowSec += dt;
}

void StatsStorage::addElectric(double dt, double amps, double watts) {
  addElectricTo(_d.days[_d.currentDayIdx], dt, amps, watts);
  addElectricTo(_d.weeks[0], dt, amps, watts);
}

void StatsStorage::addWater(double liters, double dt) {
  addWaterTo(_d.days[_d.currentDayIdx], liters, dt);
  addWaterTo(_d.weeks[0], liters, dt);
}

float StatsStorage::totalLiters() const {
  return _d.totalPulses / Cfg::PULSES_PER_LITER;
}

String StatsStorage::statsJson(const Stats& s) {
  double flow = s.flowSec > 0 ? s.volumeL * 60.0 / s.flowSec : 0;
  double iAvg = s.runSec > 0 ? s.ampSec / s.runSec : 0;
  double pAvg = s.runSec > 0 ? s.energyWh * 3600.0 / s.runSec : 0;
  String j = "{";
  j += "\"vol\":"  + String(s.volumeL, 2) + ",";
  j += "\"run\":"  + String(s.runSec, 0) + ",";
  j += "\"flow\":" + String(flow, 2) + ",";
  j += "\"iAvg\":" + String(iAvg, 2) + ",";
  j += "\"iMax\":" + String(s.maxA, 2) + ",";
  j += "\"pAvg\":" + String(pAvg, 2) + ",";
  j += "\"pMax\":" + String(s.maxW, 2) + ",";
  j += "\"wh\":"   + String(s.energyWh, 2) + "}";
  return j;
}


//mis a jour de l'historique 

// Remet a zero les jours et les semaines (et le volume total si demande)
void StatsStorage::resetHistory(bool alsoTotal) {
  memset(_d.days,  0, sizeof(_d.days));
  memset(_d.weeks, 0, sizeof(_d.weeks));
  _d.weekNumber = 1;
  _d.daysLoggedInWeek = 1;          // le jour courant et l'heure synchronisee sont conserves
  if (alsoTotal) _d.totalPulses = 0;
  save();                            // ecrit tout de suite en memoire
}


#pragma once
// =====================================================================
//  StatsStorage : statistiques jours / semaines + sauvegarde en flash
// =====================================================================
#include <Arduino.h>
#include <Preferences.h>

struct Stats {
  double volumeL;
  double flowSec;     // Temps avec de l'eau qui passe
  double runSec;      // Temps de marche de la pompe
  double ampSec;      // Pour l'intensite moyenne
  double energyWh;
  double maxA;
  double maxW;
};

constexpr int NB_WEEKS = 8;
constexpr uint32_t DATA_MAGIC = 0x504D5033;

struct SavedData {
  uint32_t magic;
  uint32_t weekNumber;       // 1, 2, 3...
  uint32_t totalPulses;
  uint32_t lastEpochSec;     // Derniere heure UNIX recue du navigateur (0 si jamais synchro)
  uint8_t  currentDayIdx;    // 0 = Lundi .. 6 = Dimanche
  uint8_t  daysLoggedInWeek; // Jours enregistres dans la semaine en cours (1..7)
  int32_t  tzOffsetSec;      // Decalage horaire local en secondes
  Stats days[7];             // 0..6 (Lundi..Dimanche)
  Stats weeks[NB_WEEKS];     // [0] = semaine en cours, [1] = precedente...
};

class StatsStorage {
public:
  void begin();
  void save();
  void resetHistory(bool alsoTotal = false);
  void saveIfDue();

  void syncBrowserDateTime(uint32_t browserEpochSec, int32_t tzOffsetSec);
  uint32_t estimatedEpoch() const;

  void addElectric(double dt, double amps, double watts);   // jour courant + semaine courante
  void addWater(double liters, double dt);
  void addPulses(uint32_t p) { _d.totalPulses += p; }

  float totalLiters() const;
  const SavedData& data() const { return _d; }

  static String statsJson(const Stats& s);

private:
  void load();
  void rotateToNewWeek();
  static uint8_t epochToMonSunIndex(uint32_t epochSec, int32_t tzOffsetSec);

  Preferences _prefs;
  SavedData _d;
  unsigned long _lastEpochSyncMs = 0;
  unsigned long _lastSaveMs = 0;
};

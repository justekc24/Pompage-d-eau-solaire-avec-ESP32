#pragma once
// =====================================================
//  Config.h : tous les reglages et brochages du projet
// ====================================================
#include <Arduino.h>

namespace Cfg {

// ---------------- Wi-Fi ----------------
constexpr const char* AP_SSID = "ESP32-Pompage-AP";
constexpr const char* AP_PASS = "12345678";          

// ---------------- Pompe / courant ----------------
constexpr float NOMINAL_CURRENT_A = 1.90f;            // Courant nominal
constexpr float SHUNT_OHMS        = 0.1f;          
constexpr unsigned long CURRENT_SAMPLE_MS = 100;
constexpr unsigned long INRUSH_IGNORE_MS  = 1000;    //le pic de demarrage
constexpr int OVERCURRENT_SAMPLES         = 5;       // 5 x 100 ms au-dessus du seuil = coupure

// ---------------- Reservoir (capteur place en haut) ----------------
constexpr float TANK_FULL_DIST_CM = 20.0f;          // Distance = 100 %
constexpr float TANK_EMPTY_DIST_CM = 40.0f;         // Distance = 0 %
constexpr float DIST_EMPTY_START_CM = 35.0f;         
constexpr float DIST_FULL_STOP_CM   = 22.0f;       

// ---------------- Mesures analogiques / debit ----------------
constexpr float VOLTAGE_DIVIDER_RATIO = 5.30f;        // A calibrer au multimetre
constexpr float PULSES_PER_LITER      = 450.0f;

// ---------------- Capteur ultrason AJ-SR04M ----------------
constexpr uint32_t      US_ECHO_TIMEOUT_US   = 8000;   // Largeur max de l'echo (~137 cm)
constexpr unsigned long US_MEASURE_PERIOD_MS = 100;    // Une mesure toutes les 100 ms (non bloquant)
constexpr float         US_MIN_CM            = 10.0f;
constexpr float         US_MAX_CM            = 450.0f; // La table de pourcentage a 451 entrees (0..450)
constexpr int           US_FAIL_LIMIT        = 20;     // 20 echecs de suite (~2 s) = capteur muet
constexpr float         US_EMA_ALPHA         = 0.45f;  // Poids de la nouvelle mesure (apres filtre median)

// ---------------- Brochage ----------------
constexpr uint8_t PIN_FLOW    = 27;
constexpr uint8_t PIN_VOLTAGE = 34;
constexpr uint8_t PIN_TRIG    = 4;
constexpr uint8_t PIN_ECHO    = 5;
constexpr uint8_t PIN_RELAY   = 18;
constexpr uint8_t PIN_BUZZER  = 19;
constexpr bool RELAY_ACTIVE_LOW   = false;
constexpr bool BUZZER_ACTIVE_HIGH = true;

constexpr uint8_t PIN_BTN_MODE  = 33;   // A auto-maintien : Auto / Manuel
constexpr uint8_t PIN_BTN_START = 25;   // Poussoir : demarrer
constexpr uint8_t PIN_BTN_STOP  = 26;   // Poussoir : arreter
constexpr uint8_t PIN_LED_AUTO  = 14;
constexpr uint8_t PIN_LED_PUMP  = 12;
constexpr uint8_t PIN_LED_WIFI  = 13;
constexpr unsigned long DEBOUNCE_MS = 50;

// ---------------- I2C / LCD ----------------
constexpr uint8_t  PIN_SDA = 21;
constexpr uint8_t  PIN_SCL = 22;
constexpr uint32_t I2C_CLOCK_HZ = 400000;   // Mettre 100000 si l'LCD ou l'INA219 deconne
constexpr uint8_t  LCD_ADDR = 0x27;

// ---------------- Sauvegarde ----------------
constexpr unsigned long SAVE_PERIOD_MS = 300000UL;   // Toutes les 5 min (menage la flash)

//------------Gestion de manque d'eau à pomper--------
constexpr unsigned long DRY_CHECK_DELAY_MS = 2000;  // delai avant verification
constexpr uint32_t      DRY_MIN_PULSES     = 2;     // impulsions minimum attendues
}  // namespace Cfg

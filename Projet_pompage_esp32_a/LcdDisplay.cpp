#include "LcdDisplay.h"
#include "Config.h"

LcdDisplay::LcdDisplay() : _lcd(Cfg::LCD_ADDR, 20, 4) {
  for (int i = 0; i < 4; i++) _cache[i][0] = '\0';
}

void LcdDisplay::begin() {
  _lcd.init();
  _lcd.backlight();
  _lcd.clear();
  _lcd.print("Initialisation...");
}

void LcdDisplay::clearScreen() {
  _lcd.clear();
  for (int i = 0; i < 4; i++) _cache[i][0] = '\0';
}

void LcdDisplay::line(uint8_t row, const char* text) {
  char buf[21];
  snprintf(buf, sizeof(buf), "%-20s", text);       // complete a 20 caracteres, tronque si trop long
  if (strcmp(buf, _cache[row]) == 0) return;       // rien n'a change : pas de trafic I2C
  _lcd.setCursor(0, row);
  _lcd.print(buf);
  strcpy(_cache[row], buf);
}

void LcdDisplay::update(const LcdView& v) {
  char t[64];

  snprintf(t, sizeof(t), "Bat:%.1fV Niv:%d%%", v.batteryV, v.levelPct);
  line(0, t);

  snprintf(t, sizeof(t), "D:%.1fL/m T:%.0fL", v.flowLpm, v.totalL);
  line(1, t);

  snprintf(t, sizeof(t), "I:%.2fA P:%.1fW", v.currentA, v.powerW);
  line(2, t);

  snprintf(t, sizeof(t), "%s %s%s",
           v.autoMode ? "AUTO" : "MAN ",
           v.pumpRunning ? "POMPE:ON " : "POMPE:OFF",
           v.trip ? " TRIP" : "");
  line(3, t);
}

#pragma once
// =====================================================================
//  OtaUpdater : mise a jour firmware par la page web (POST /update)
// =====================================================================
#include <Arduino.h>
#include <WebServer.h>
#include <functional>

class OtaUpdater {
public:
  // onStart : appele au debut de l'envoi (couper la pompe, sauver les stats...)
  void begin(WebServer& server, std::function<void()> onStart);

private:
  void handleUpload();
  void handleDone();

  WebServer* _server = nullptr;
  std::function<void()> _onStart;
};

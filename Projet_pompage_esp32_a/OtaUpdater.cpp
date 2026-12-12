#include "OtaUpdater.h"
#include <Update.h>

void OtaUpdater::begin(WebServer& server, std::function<void()> onStart) {
  _server = &server;
  _onStart = onStart;
  _server->on("/update", HTTP_POST,
              [this]() { handleDone(); },
              [this]() { handleUpload(); });
}

void OtaUpdater::handleUpload() {
  HTTPUpload& upload = _server->upload();

  if (upload.status == UPLOAD_FILE_START) {
    if (_onStart) _onStart();                       // securite avant l'ecriture flash
    Serial.printf("OTA Debut : %s\n", upload.filename.c_str());
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);

  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) Update.printError(Serial);

  } else if (upload.status == UPLOAD_FILE_END) {
    if (Update.end(true)) Serial.printf("OTA Termine : %u octets\n", (unsigned)upload.totalSize);
    else Update.printError(Serial);

  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    Update.abort();
    Serial.println("OTA Annule");
  }
}

void OtaUpdater::handleDone() {
  bool ok = !Update.hasError();
  _server->send(200, "text/plain",
                ok ? "Mise a jour reussie ! Redemarrage de l'ESP32..." : "Echec de la mise a jour OTA.");
  if (ok) {
    delay(500);
    ESP.restart();
  }
}

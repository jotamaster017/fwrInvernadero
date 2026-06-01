#include "conexionTelegram.h"
#include "epromSetup.h"        // porque guarda reconexiones WiFi
#include "invernadero.h"  // porque llama a activarSlot()
#include "telegramBot.h"  // porque necesita procesarComando()

void revisarTelegram() {
  unsigned long ahora = millis();

  if (ahora - ultimoCheckTelegram < intervaloCheckTelegram) return;
  ultimoCheckTelegram = ahora;

  if (WiFi.status() != WL_CONNECTED) {
   // Serial.println("⚠️ WiFi desconectado, no se puede revisar Telegram.");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + telegramToken + "/getUpdates?offset=" + String(lastUpdateId + 1);
  http.begin(client, url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      JsonArray result = doc["result"].as<JsonArray>();
      if (result.size() > 0) {
        ultimoMensaje = ahora;  // 🔹 actualizamos el último mensaje
      }

      for (JsonObject mensaje : result) {
        lastUpdateId = mensaje["update_id"].as<long>();
        //String texto = mensaje["message"]["text"].as<String>();
        inUserText = mensaje["message"]["text"].as<String>();
        inUserText.trim();
        inUserText.toLowerCase();
        if(reset_esp_status){
          enviarTelegram("Reinicio Exitoso...");
          reset_esp_status=false;
          saveSetupEprom();
        }else{procesarComando(inUserText);}
        
        
      }
    }
  }
  http.end();

  // 🔹 Ajustar intervalo según inactividad
  if (ahora - ultimoMensaje > modoAhorroTiempo) {
    intervaloCheckTelegram = 60000;  // 1 minuto
    //Serial.println("⚠️ Modo ahorro de peticiones cada minuto");
  } else {
    intervaloCheckTelegram = 3000;  // 3 segundos
    //Serial.println("⚠️ Modo  peticiones cada tres segundos");
  }
}




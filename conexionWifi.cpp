
#include "conexionWifi.h"
#include "epromSetup.h"

void conectarWiFi() {
  Serial.println("🔧 Intentando conectar Wi-Fi con WiFiManager...");
  WiFi.mode(WIFI_STA);  // modo estación (seguro)//para wroom
  WiFiManager wm;

  bool conectado = wm.autoConnect("PLC_ESP32");
  if (!conectado) {
    Serial.println("⚠️ Falló la conexión. Reiniciando...");
    ESP.restart();
  }

  Serial.println("✅ Conectado a Wi-Fi: " + WiFi.SSID());
  reconexionesWiFi++;  // contar reconexiones
  saveSetupEprom();    // guardar el contador
}


int intentosFallidosWiFi = 0;  // contador global de fallos

bool conectado = false;      // indica si Wi-Fi está conectado
bool pingExitoso = false;    // indica si el último ping funcionó

void gestionarWiFi() {
  static unsigned long ultimoPing = 0;   // último ping a internet
  static unsigned long ultimoCheck = 0;  // último chequeo rápido de Wi-Fi

  unsigned long ahora = millis();
  int accion = -1;  // decidir qué acción tomar

  // ------------------------
  // 1️⃣ Ping a internet cada 5 minutos
  // ------------------------
  if (ahora - ultimoPing >= 300000) {  // 5 min
    ultimoPing = ahora;
    WiFiClient client;
    if (client.connect("8.8.8.8", 53)) {
      client.stop();
      pingExitoso = true;
      accion = 3;  // ping exitoso
      Serial.println("✅ Wi-Fi ping exitoso");
    } else {
      pingExitoso = false;
      Serial.println("🔧 Wi-Fi sin conexion, ping fallido, reconectando...");
      accion = 2;  // reconexión completa
    }
  }

  // ------------------------
  // 2️⃣ Chequeo rápido de conexión cada 2 minutos
  // ------------------------
  if (ahora - ultimoCheck >= 120000) {  // 2 min
    ultimoCheck = ahora;
    if (WiFi.status() == WL_CONNECTED) {
      intentosFallidosWiFi = 0;  // resetear contador de fallos global
      conectado = true;
      accion = 0;                // todo bien
    } else if (ahora - ultimoIntentoWiFi >= intervaloRecon) {
      ultimoIntentoWiFi = ahora;
      intentosFallidosWiFi++;
      conectado = false;
      if (intentosFallidosWiFi <= 3) {
        accion = 1;  // intento rápido de reconexión
      } else {
        accion = 2;  // reconexión completa
        intentosFallidosWiFi = 0;  // resetear para el próximo ciclo
      }
    }
  }

  // ------------------------
  // 3️⃣ Ejecutar acción
  // ------------------------
  switch (accion) {
    case 0: // Wi-Fi funcionando
      if (!conectado) {
        Serial.println("✅ Wi-Fi conectado");
        conectado = true;
      }
      break;

    case 1: // Reconexión rápida
      Serial.println("⚠️ Intento rápido de reconexión...");
      WiFi.disconnect(true);
      WiFi.reconnect();

      reconexionesWiFi++;
      saveSetupEprom();
      break;

    case 2: // Reconexión completa
      Serial.println("🔧 Forzando reconexión Wi-Fi...");
      WiFi.disconnect(true);
      delay(500);
      WiFi.begin();
     
      reconexionesWiFi++;
      saveSetupEprom();
      break;

    case 3: // Ping exitoso
      if (!pingExitoso) {
        Serial.println("✅ Wi-Fi ping exitoso");
        pingExitoso = true;
      }
      break;

    default:
      break;
  }
}
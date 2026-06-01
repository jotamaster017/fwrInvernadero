#include "config.h"
#include "conexionWifi.h"
#include "conexionTelegram.h"
#include "invernadero.h"
#include "epromSetup.h"
#include "telegramBot.h"
#include "modulo_rtc.h"

void setup() {
    Serial.begin(115200);
    delay(1000);

    configRelay();
    cargarSetupEprom();

    // Conexión inicial Wi-Fi (bloqueante solo en setup/core 0)
    conectarWiFi();  

    dht.begin();
    initRTC();
    //inicializarSlots();

    // Crear tarea principal del invernadero en core 1, con más stack
    xTaskCreatePinnedToCore(loop2, "loop_2", 8192, NULL, 1, &Task0, 1);

    contadorResets++;
    saveSetupEprom();
}
void loop() {
    // Solo tareas livianas en core 0
    leerDHT();      // lectura rápida
    manejarSlots(); // lógica rápida
    controlRelays();

    activacionAutomatica();
     // 🔎 Monitoreo de recursos cada 5 segundos
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 5000) {
        lastPrint = millis();
        
        // Heap libre
        Serial.print("📦 Heap libre: ");
        Serial.print(ESP.getFreeHeap());
        Serial.println(" bytes");

        // Stack libre de loop() (Arduino task principal)
        Serial.print("🧵 Stack libre loop(): ");
        Serial.print(uxTaskGetStackHighWaterMark(NULL)); 
        Serial.println(" palabras (~4 bytes cada una)");

        // Stack libre de loop2
        Serial.print("🧵 Stack libre loop2: ");
        Serial.print(uxTaskGetStackHighWaterMark(Task0)); 
        Serial.println(" palabras (~4 bytes cada una)");

        Serial.println("---------------------------");
    }
    delay(10);      // ceder tiempo a FreeRTOS
}
void loop2(void* parameter) {
    while(true) {
      // Solo tareas core 2
        gestionarWiFi();     // no bloqueante
        revisarTelegram();   // HTTP no bloqueante
        vTaskDelay(pdMS_TO_TICKS(100)); // cede 100ms
    }
}
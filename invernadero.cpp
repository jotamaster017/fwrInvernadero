
#include "config.h"
#include "invernadero.h"
#include "telegramBot.h"
#include "modulo_rtc.h"
#include "epromSetup.h"
//var locales
unsigned long slotStartTime[4] = {0, 0, 0, 0}; // Tiempo slots

void leerDHT() {
  if (millis() - ultimoDHT >= 2000) {
    ultimoDHT = millis();
    humedad = dht.readHumidity();
    temperatura = dht.readTemperature();

    if (isnan(humedad) || isnan(temperatura)) {
      Serial.println("⚠️ Error al leer DHT22");
    } else {
    }
  }
}
void configRelay() {
  pinMode(RELAY_1, OUTPUT);
  pinMode(RELAY_2, OUTPUT);
  pinMode(RELAY_3, OUTPUT);
  pinMode(RELAY_4, OUTPUT);

  digitalWrite(RELAY_1, HIGH);
  digitalWrite(RELAY_2, HIGH);
  digitalWrite(RELAY_3, HIGH);
  digitalWrite(RELAY_4, HIGH);
}
void controlRelays() {
  // Activo en LOW: cuando el slot está en true => escribir LOW
  digitalWrite(RELAY_1, slot_1 ? LOW : HIGH);
  digitalWrite(RELAY_2, slot_2 ? LOW : HIGH);
  digitalWrite(RELAY_3, slot_3 ? LOW : HIGH);
  digitalWrite(RELAY_4, slot_4 ? LOW : HIGH);
}
void inicializarSlots() {

}
void secuencialTest() {
  // 1️⃣ Enviar info de sensores
  String mensaje = "🔧 PRUEBA\n🌡 Temp: " + String(temperatura, 1) + "°C\n💧 Hum: " + String(humedad, 1) + "%";
  enviarTelegram(mensaje);
  // 2️⃣ Activar relés uno por uno por 2 segundos
  unsigned long inicio;
  // Relay 1
  slot_1 = true;
  inicio = millis();
  while (millis() - inicio < 2000) { /* esperar sin bloquear loop */
  }
  // Relay 2
  slot_1 = false;
  slot_2 = true;
  inicio = millis();
  while (millis() - inicio < 2000) {}
  // Relay 3
  slot_2 = false;
  slot_3 = true;
  inicio = millis();
  while (millis() - inicio < 2000) {}
  // Relay 4
  slot_3 = false;
  slot_4 = true;
  inicio = millis();
  while (millis() - inicio < 2000) {}
  // 3️⃣ Apagar todos
  slot_1 = slot_2 = slot_3 = slot_4 = false;
  enviarTelegram("✅ Prueba completada, todos los relés apagados");
}

void manejarSlots() {
  unsigned long ahora = millis();

  // Slot 1
  if (slot_1) {
    if (slotStartTime[0] == 0) slotStartTime[0] = ahora;           // marcar inicio
    else if (ahora - slotStartTime[0] >= time_slot_1 * 1000) {    // tiempo cumplido
      slot_1 = false;
      slotStartTime[0] = 0;
      enviarTelegram("✅ slot 1 apagado");
    }
  }

  // Slot 2
  if (slot_2) {
    if (slotStartTime[1] == 0) slotStartTime[1] = ahora;
    else if (ahora - slotStartTime[1] >= time_slot_2 * 1000) {
      slot_2 = false;
      slotStartTime[1] = 0;
      enviarTelegram("✅ slot 2 apagado");
    }
  }

  // Slot 3
  if (slot_3) {
    if (slotStartTime[2] == 0) slotStartTime[2] = ahora;
    else if (ahora - slotStartTime[2] >= time_slot_3 * 1000) {
      slot_3 = false;
      slotStartTime[2] = 0;
      enviarTelegram("✅ slot 3 apagado");
    }
  }

  // Slot 4
  if (slot_4) {
    if (slotStartTime[3] == 0) slotStartTime[3] = ahora;
    else if (ahora - slotStartTime[3] >= time_slot_4 * 1000) {
      slot_4 = false;
      slotStartTime[3] = 0;
      enviarTelegram("✅ slot 4 apagado");
    }
  }
}
void activarSlot(int slot) {
  switch (slot) {
    case 1: slot_1 = true; enviarTelegram("✅ slot 1 encendido");break;
    case 2: slot_2 = true; enviarTelegram("✅ slot 2 encendido");break;
    case 3: slot_3 = true; enviarTelegram("✅ slot 3 encendido");break;
    case 4: slot_4 = true; enviarTelegram("✅ slot 4 encendido");break;
    default: Serial.println("⚠️ Slot inválido"); break;
  }
}
// Función para calcular tiempo restante de cada slot
String consultarTiempoActivacion() {
    unsigned long ahora = millis();
    String mensaje = "⏱ Tiempo restante para próximo riego:\n";

    unsigned long program_slots[4] = { program_slot_1, program_slot_2, program_slot_3, program_slot_4 };

    for (int i = 0; i < 4; i++) {
        unsigned long intervalo_ms = program_slots[i] * 3600000UL; // horas → ms
        unsigned long ultimo = slotStartTime[i]; // última activación

        long restante_ms;

        if (program_slots[i] <= 0) {
            mensaje += "Slot " + String(i+1) + ": Inactivo\n";
            continue;
        }

        if (ultimo == 0) {
            // nunca activado: activación inmediata
            restante_ms = 0;
        } else {
            restante_ms = (long)(intervalo_ms - (ahora - ultimo));
            if (restante_ms < 0) restante_ms = 0;
        }

        int horas = restante_ms / 3600000UL;
        int minutos = (restante_ms % 3600000UL) / 60000UL;
        int segundos = (restante_ms % 60000UL) / 1000UL;

        mensaje += "Slot " + String(i+1) + ": " + String(horas) + "h "
                   + String(minutos) + "m " + String(segundos) + "s\n";
    }

    return mensaje;
}

//bool slot_iniciado[4] = { false, false, false, false };

void activacionAutomatica() {
    int hora_actual   = getHoraRTC();
    int minuto_actual = getMinutoRTC();

    // SLOT 1
    if (!slot_iniciado[0] && program_slot_1 > 0 &&
        hora_actual == hora_inicio_slot_1 && minuto_actual == minuto_inicio_slot_1) {
        slot_1 = true;
        enviarTelegram("💧 Slot 1 ACTIVADO (primera vez)");
        hora_temporal_slot_1   = (hora_inicio_slot_1 + program_slot_1) % 24;
        minuto_temporal_slot_1 = minuto_inicio_slot_1;
        slot_iniciado[0] = true;
        saveSetupEprom();
    } else if (slot_iniciado[0] && program_slot_1 > 0 &&
               hora_actual == hora_temporal_slot_1 && minuto_actual == minuto_inicio_slot_1) {
        slot_1 = true;
        enviarTelegram("💧 Slot 1 ACTIVADO");
        hora_temporal_slot_1 = (hora_temporal_slot_1 + program_slot_1) % 24;
        saveSetupEprom();
    }

    // SLOT 2
    if (!slot_iniciado[1] && program_slot_2 > 0 &&
        hora_actual == hora_inicio_slot_2 && minuto_actual == minuto_inicio_slot_2) {
        slot_2 = true;
        enviarTelegram("💧 Slot 2 ACTIVADO (primera vez)");
        hora_temporal_slot_2   = (hora_inicio_slot_2 + program_slot_2) % 24;
        minuto_temporal_slot_2 = minuto_inicio_slot_2;
        slot_iniciado[1] = true;
        saveSetupEprom();
    } else if (slot_iniciado[1] && program_slot_2 > 0 &&
               hora_actual == hora_temporal_slot_2 && minuto_actual == minuto_inicio_slot_2) {
        slot_2 = true;
        enviarTelegram("💧 Slot 2 ACTIVADO");
        hora_temporal_slot_2 = (hora_temporal_slot_2 + program_slot_2) % 24;
        saveSetupEprom();
    }

    // SLOT 3
    if (!slot_iniciado[2] && program_slot_3 > 0 &&
        hora_actual == hora_inicio_slot_3 && minuto_actual == minuto_inicio_slot_3) {
        slot_3 = true;
        enviarTelegram("💧 Slot 3 ACTIVADO (primera vez)");
        hora_temporal_slot_3   = (hora_inicio_slot_3 + program_slot_3) % 24;
        minuto_temporal_slot_3 = minuto_inicio_slot_3;
        slot_iniciado[2] = true;
        saveSetupEprom();
    } else if (slot_iniciado[2] && program_slot_3 > 0 &&
               hora_actual == hora_temporal_slot_3 && minuto_actual == minuto_inicio_slot_3) {
        slot_3 = true;
        enviarTelegram("💧 Slot 3 ACTIVADO");
        hora_temporal_slot_3 = (hora_temporal_slot_3 + program_slot_3) % 24;
        saveSetupEprom();
    }

    // SLOT 4
    if (!slot_iniciado[3] && program_slot_4 > 0 &&
        hora_actual == hora_inicio_slot_4 && minuto_actual == minuto_inicio_slot_4) {
        slot_4 = true;
        enviarTelegram("💧 Slot 4 ACTIVADO (primera vez)");
        hora_temporal_slot_4   = (hora_inicio_slot_4 + program_slot_4) % 24;
        minuto_temporal_slot_4 = minuto_inicio_slot_4;
        slot_iniciado[3] = true;
        saveSetupEprom();
    } else if (slot_iniciado[3] && program_slot_4 > 0 &&
               hora_actual == hora_temporal_slot_4 && minuto_actual == minuto_inicio_slot_4) {
        slot_4 = true;
        enviarTelegram("💧 Slot 4 ACTIVADO");
        hora_temporal_slot_4 = (hora_temporal_slot_4 + program_slot_4) % 24;
        saveSetupEprom();
    }
}
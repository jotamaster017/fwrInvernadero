
#include "epromSetup.h"
//funciones eprom
void saveSetupEprom() {
  EEPROM.begin(512);

  // Tiempos de activación
  EEPROM.write(ADDR_TIME_SLOT_1, time_slot_1);
  EEPROM.write(ADDR_TIME_SLOT_2, time_slot_2);
  EEPROM.write(ADDR_TIME_SLOT_3, time_slot_3);
  EEPROM.write(ADDR_TIME_SLOT_4, time_slot_4);

  // Programación/horario de activacion de relés
  EEPROM.write(ADDR_PROGRAM_SLOT_1, program_slot_1);
  EEPROM.write(ADDR_PROGRAM_SLOT_2, program_slot_2);
  EEPROM.write(ADDR_PROGRAM_SLOT_3, program_slot_3);
  EEPROM.write(ADDR_PROGRAM_SLOT_4, program_slot_4);

  EEPROM.write(ADDR_HORA_INICIO_SLOT_1, hora_inicio_slot_1);
  EEPROM.write(ADDR_HORA_INICIO_SLOT_2, hora_inicio_slot_2);
  EEPROM.write(ADDR_HORA_INICIO_SLOT_3, hora_inicio_slot_3);
  EEPROM.write(ADDR_HORA_INICIO_SLOT_4, hora_inicio_slot_4);

  // Minutos de inicio
  EEPROM.write(ADDR_MINUTO_INICIO_SLOT_1, minuto_inicio_slot_1);
  EEPROM.write(ADDR_MINUTO_INICIO_SLOT_2, minuto_inicio_slot_2);
  EEPROM.write(ADDR_MINUTO_INICIO_SLOT_3, minuto_inicio_slot_3);
  EEPROM.write(ADDR_MINUTO_INICIO_SLOT_4, minuto_inicio_slot_4);

  EEPROM.write(ADDR_HORA_TEMPORAL_SLOT_1, hora_temporal_slot_1);
  EEPROM.write(ADDR_HORA_TEMPORAL_SLOT_2, hora_temporal_slot_2);
  EEPROM.write(ADDR_HORA_TEMPORAL_SLOT_3, hora_temporal_slot_3);
  EEPROM.write(ADDR_HORA_TEMPORAL_SLOT_4, hora_temporal_slot_4);

  // Minutos temporales (para el próximo riego)
  EEPROM.write(ADDR_MINUTO_TEMPORAL_SLOT_1, minuto_temporal_slot_1);
  EEPROM.write(ADDR_MINUTO_TEMPORAL_SLOT_2, minuto_temporal_slot_2);
  EEPROM.write(ADDR_MINUTO_TEMPORAL_SLOT_3, minuto_temporal_slot_3);
  EEPROM.write(ADDR_MINUTO_TEMPORAL_SLOT_4, minuto_temporal_slot_4);
  //banderas para primera activacion
  EEPROM.write(ADDR_SLOT1_INICIADO, slot_iniciado[0]);
  EEPROM.write(ADDR_SLOT2_INICIADO, slot_iniciado[1]);
  EEPROM.write(ADDR_SLOT3_INICIADO, slot_iniciado[2]);
  EEPROM.write(ADDR_SLOT4_INICIADO, slot_iniciado[3]);


  // debug
  EEPROM.write(ADDR_RESETS, contadorResets);
  EEPROM.write(ADDR_WIFI_RECON, reconexionesWiFi);
  EEPROM.write(ADDR_RESET_ESP_STATUS, reset_esp_status);


  EEPROM.commit();
}

// Cargar todos los valores desde EEPROM
void cargarSetupEprom() {
  EEPROM.begin(512);

  // Tiempos de activación
  time_slot_1 = EEPROM.read(ADDR_TIME_SLOT_1);
  time_slot_2 = EEPROM.read(ADDR_TIME_SLOT_2);
  time_slot_3 = EEPROM.read(ADDR_TIME_SLOT_3);
  time_slot_4 = EEPROM.read(ADDR_TIME_SLOT_4);

  // Programación de relés
  program_slot_1 = EEPROM.read(ADDR_PROGRAM_SLOT_1);
  program_slot_2 = EEPROM.read(ADDR_PROGRAM_SLOT_2);
  program_slot_3 = EEPROM.read(ADDR_PROGRAM_SLOT_3);
  program_slot_4 = EEPROM.read(ADDR_PROGRAM_SLOT_4);

  hora_inicio_slot_1 = EEPROM.read(ADDR_HORA_INICIO_SLOT_1);
  hora_inicio_slot_2 = EEPROM.read(ADDR_HORA_INICIO_SLOT_2);
  hora_inicio_slot_3 = EEPROM.read(ADDR_HORA_INICIO_SLOT_3);
  hora_inicio_slot_4 = EEPROM.read(ADDR_HORA_INICIO_SLOT_4);

  // Minuto inicio
  minuto_inicio_slot_1 = EEPROM.read(ADDR_MINUTO_INICIO_SLOT_1);
  minuto_inicio_slot_2 = EEPROM.read(ADDR_MINUTO_INICIO_SLOT_2);
  minuto_inicio_slot_3 = EEPROM.read(ADDR_MINUTO_INICIO_SLOT_3);
  minuto_inicio_slot_4 = EEPROM.read(ADDR_MINUTO_INICIO_SLOT_4);

  hora_temporal_slot_1 = EEPROM.read(ADDR_HORA_TEMPORAL_SLOT_1);
  hora_temporal_slot_2 = EEPROM.read(ADDR_HORA_TEMPORAL_SLOT_2);
  hora_temporal_slot_3 = EEPROM.read(ADDR_HORA_TEMPORAL_SLOT_3);
  hora_temporal_slot_4 = EEPROM.read(ADDR_HORA_TEMPORAL_SLOT_4);

  // Minuto temporal
  minuto_temporal_slot_1 = EEPROM.read(ADDR_MINUTO_TEMPORAL_SLOT_1);
  minuto_temporal_slot_2 = EEPROM.read(ADDR_MINUTO_TEMPORAL_SLOT_2);
  minuto_temporal_slot_3 = EEPROM.read(ADDR_MINUTO_TEMPORAL_SLOT_3);
  minuto_temporal_slot_4 = EEPROM.read(ADDR_MINUTO_TEMPORAL_SLOT_4);
  //banderas para primera activacion
  slot_iniciado[0] = EEPROM.read(ADDR_SLOT1_INICIADO);
  slot_iniciado[1] = EEPROM.read(ADDR_SLOT2_INICIADO);
  slot_iniciado[2] = EEPROM.read(ADDR_SLOT3_INICIADO);
  slot_iniciado[3] = EEPROM.read(ADDR_SLOT4_INICIADO);


  //debug
  contadorResets = EEPROM.read(ADDR_RESETS);
  reconexionesWiFi = EEPROM.read(ADDR_WIFI_RECON);
  reset_esp_status = EEPROM.read(ADDR_RESET_ESP_STATUS);
}

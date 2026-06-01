#pragma once
//librerias
#include <WiFiManager.h>
#include <DHT.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>  // ✅ para HTTPS
#include <ArduinoJson.h>       // ✅ para parsear JSON de Telegram
#include <EEPROM.h>

//definir pines
#define RELAY_1 32
#define RELAY_2 33
#define RELAY_3 25
#define RELAY_4 26
#define DHTPIN 4
#define DHTTYPE DHT22

//variables eprom
#define ADDR_TIME_SLOT_1 0
#define ADDR_TIME_SLOT_2 1
#define ADDR_TIME_SLOT_3 2
#define ADDR_TIME_SLOT_4 3

#define ADDR_PROGRAM_SLOT_1 4
#define ADDR_PROGRAM_SLOT_2 5
#define ADDR_PROGRAM_SLOT_3 6
#define ADDR_PROGRAM_SLOT_4 7

#define ADDR_HORA_INICIO_SLOT_1 8
#define ADDR_HORA_INICIO_SLOT_2 9
#define ADDR_HORA_INICIO_SLOT_3 10
#define ADDR_HORA_INICIO_SLOT_4 11

#define ADDR_HORA_TEMPORAL_SLOT_1 12
#define ADDR_HORA_TEMPORAL_SLOT_2 13
#define ADDR_HORA_TEMPORAL_SLOT_3 14
#define ADDR_HORA_TEMPORAL_SLOT_4 15

// Minutos de inicio (reservados después)
#define ADDR_MINUTO_INICIO_SLOT_1 16
#define ADDR_MINUTO_INICIO_SLOT_2 17
#define ADDR_MINUTO_INICIO_SLOT_3 18
#define ADDR_MINUTO_INICIO_SLOT_4 19

// Minutos temporales (próximo riego)
#define ADDR_MINUTO_TEMPORAL_SLOT_1 20
#define ADDR_MINUTO_TEMPORAL_SLOT_2 21
#define ADDR_MINUTO_TEMPORAL_SLOT_3 22
#define ADDR_MINUTO_TEMPORAL_SLOT_4 23

//banderas de activacion por primera vez
#define ADDR_SLOT1_INICIADO 40
#define ADDR_SLOT2_INICIADO 41
#define ADDR_SLOT3_INICIADO 42
#define ADDR_SLOT4_INICIADO 43

//debug reinicios y desconeciones
#define ADDR_RESETS 250      // EEPROM: total de reinicios
#define ADDR_WIFI_RECON 251  // EEPROM: total de reconexiones Wi-Fi
#define ADDR_RESET_ESP_STATUS 252  // EEPROM: total de reconexiones Wi-Fi
// ---- Solo DECLARACIONES ----
extern DHT dht;   // ✅ No lo creas aquí, solo lo declaras

extern unsigned int contadorResets;
extern unsigned int reconexionesWiFi;

extern unsigned long ultimoIntentoWiFi;
extern const unsigned long intervaloRecon;

extern float temperatura;
extern float humedad;
extern unsigned long ultimoDHT;


extern bool slot_1;
extern bool slot_2;
extern bool slot_3;
extern bool slot_4;

extern int time_slot_1;
extern int time_slot_2;
extern int time_slot_3;
extern int time_slot_4;

extern int program_slot_1;
extern int program_slot_2;
extern int program_slot_3;
extern int program_slot_4;

extern int hora_temporal_slot_1;
extern int hora_temporal_slot_2;
extern int hora_temporal_slot_3;
extern int hora_temporal_slot_4;

// Minutos temporales de slots
extern int minuto_temporal_slot_1;
extern int minuto_temporal_slot_2;
extern int minuto_temporal_slot_3;
extern int minuto_temporal_slot_4;

extern int hora_inicio_slot_1;
extern int hora_inicio_slot_2;
extern int hora_inicio_slot_3;
extern int hora_inicio_slot_4;

// Minutos de inicio de slots
extern int minuto_inicio_slot_1;
extern int minuto_inicio_slot_2;
extern int minuto_inicio_slot_3;
extern int minuto_inicio_slot_4;


extern bool slot_iniciado[4];

extern bool reset_esp_status;

//extern unsigned long slotStartTime[4];  // Para 4 slots

extern TaskHandle_t Task0;


extern String inUserText;//texto respuesta de telegram
extern String telegramToken;
extern String chatID;
extern unsigned long ultimoCheckTelegram;
extern String ultimoUpdateId;
extern long lastUpdateId;
extern unsigned long intervaloCheckTelegram;
extern unsigned long ultimoMensaje;
extern const unsigned long modoAhorroTiempo;

extern bool flagReset;
extern bool resetProcesado;

void checkReset();  // reemplaza resetEsp

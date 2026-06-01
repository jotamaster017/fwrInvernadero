#include "config.h"

// --- Definiciones de variables globales ---
// ⚠️ Aquí NO usamos 'extern', porque esto es la definición real de cada variable.

unsigned int contadorResets = 0;    // Reinicios totales
unsigned int reconexionesWiFi = 0;  // Reconexiones Wi-Fi desde que se encendió

unsigned long ultimoIntentoWiFi = 0;       
const unsigned long intervaloRecon = 10000; // Intentar reconectar cada 10 segundos

//unsigned long slotStartTime[4] = {0, 0, 0, 0}; // Tiempo slots

DHT dht(DHTPIN, DHTTYPE);

float temperatura = 0;
float humedad = 0;
unsigned long ultimoDHT = 0;

extern bool reset=false;

String inUserText;//texto respuesta de telegram 

// Estados lógicos de cada relay
bool slot_1 = false;
bool slot_2 = false;
bool slot_3 = false;
bool slot_4 = false;

// Tiempo de ejecución relay
int time_slot_1 = 10;
int time_slot_2 = 10;
int time_slot_3 = 10;
int time_slot_4 = 10;

// Tiempo de programación de relays
int program_slot_1 = 10;
int program_slot_2 = 10;
int program_slot_3 = 10;
int program_slot_4 = 10;

int hora_temporal_slot_1 = 0;
int hora_temporal_slot_2 = 0;
int hora_temporal_slot_3 = 0;
int hora_temporal_slot_4 = 0;
// Minutos temporales de slots
int minuto_temporal_slot_1 = 0;
int minuto_temporal_slot_2 = 0;
int minuto_temporal_slot_3 = 0;
int minuto_temporal_slot_4 = 0;

int hora_inicio_slot_1 = 0;
int hora_inicio_slot_2 = 0;
int hora_inicio_slot_3 = 0;
int hora_inicio_slot_4 = 0;

// Minutos de inicio de slots
int minuto_inicio_slot_1 = 0;
int minuto_inicio_slot_2 = 0;
int minuto_inicio_slot_3 = 0;
int minuto_inicio_slot_4 = 0;

bool slot_iniciado[4] = { false, false, false, false };



bool reset_esp_status = false;

// Multitarea
TaskHandle_t Task0;

// --- Token y datos de Telegram ---
String telegramToken = "8345492762:AAEQcuJPHDAs8rwHAG-lrD4qEy4cKAhXnjU";
String chatID = "-1003072728653";

unsigned long ultimoCheckTelegram = 0;
String ultimoUpdateId = "";
long lastUpdateId = 0;  

unsigned long intervaloCheckTelegram = 3000;
unsigned long ultimoMensaje = 0;                
const unsigned long modoAhorroTiempo = 300000;  // 5 minutos

bool flagReset = false;
bool resetProcesado = false;
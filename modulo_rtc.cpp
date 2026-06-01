#include <Wire.h>
#include "RTClib.h"
#include "modulo_rtc.h"

RTC_DS1307 rtc;

void initRTC() {
  Wire.begin(21, 22);  // Pines del ESP32
  rtc.begin();
}
void ajustarRTC(int hora, int minuto, int segundo) {
  DateTime now = rtc.now();
  rtc.adjust(DateTime(
    now.year(),
    now.month(),
    now.day(),
    hora,
    minuto,
    segundo
  ));
  Serial.printf("✅ RTC ajustado manualmente a %02d:%02d:%02d\n", hora, minuto, segundo);
}

String leerHoraRTC() {
  DateTime now = rtc.now();

  char buffer[20];
  sprintf(buffer, "%02d:%02d:%02d %02d/%02d/%04d",
          now.hour(), now.minute(), now.second(),
          now.day(), now.month(), now.year());

  return String(buffer);
}

int leerHoraRTC_int() {
  DateTime now = rtc.now();
   return now.hour() * 3600UL + now.minute() * 60UL + now.second();
}
int getHoraRTC() {
  DateTime now = rtc.now();
  return now.hour();  // solo la hora (0-23)
}
int getMinutoRTC() {
  DateTime now = rtc.now();
  return now.minute();
}
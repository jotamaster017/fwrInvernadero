#pragma once
#include "config.h"

void initRTC();
String leerHoraRTC();
int leerHoraRTC_int();
int getHoraRTC();
int getMinutoRTC();
void ajustarRTC(int hora, int minuto, int segundo);
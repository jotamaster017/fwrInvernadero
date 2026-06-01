#pragma once
#include "config.h"

void leerDHT();
void configRelay();
void controlRelays();
void inicializarSlots();
void secuencialTest();
void manejarSlots();
void activarSlot(int slot);
void activacionAutomatica();
String consultarTiempoActivacion();//retorna el mensaje txt
void actualizarUltimaActivacionSlot(int slot); // actualizar cuando se activa o se cambia horario
#include "telegramBot.h"
#include "invernadero.h"
#include "epromSetup.h"
#include "modulo_rtc.h"

int slotSeleccionado = 0;  // 0 = ninguno seleccionado
// -----------------------------------------------------------------------⚠️⚠️⚠️ Procesar comando recibido⚠️⚠️⚠️ ------------------------------------------------------
// --- Enviar mensaje a Telegram ---
void enviarTelegram(String mensaje) {
  if (mensaje == "") return;  // ✅ No envía si está vacío

  mensaje.replace(" ", "%20");
  mensaje.replace("\n", "%0A");

  String urlSend = "https://api.telegram.org/bot" + telegramToken + "/sendMessage?chat_id=" + chatID + "&text=" + mensaje;

  HTTPClient http;
  Serial.println("📡 URL a enviar:");
  Serial.println(urlSend);
  http.begin(urlSend);
  int code = http.GET();
  Serial.print("📤 Respuesta enviada, código HTTP: ");
  Serial.println(code);
  if (code > 0) Serial.println(http.getString());
  http.end();
}



void procesarComando(String cmd) {
  cmd.trim();
  cmd.toLowerCase();

  String respuesta;
  int opcion = -1;  // selector para el switch

  if (cmd.startsWith("hola")) opcion = 1;
  else if (cmd.startsWith("nuevo tiempo de activacion s1") || cmd.startsWith("ntas1")) opcion = 2;
  else if (cmd.startsWith("nuevo tiempo de activacion s2") || cmd.startsWith("ntas2")) opcion = 3;
  else if (cmd.startsWith("nuevo tiempo de activacion s3") || cmd.startsWith("ntas3")) opcion = 4;
  else if (cmd.startsWith("nuevo tiempo de activacion s4") || cmd.startsWith("ntas4")) opcion = 5;

  else if (cmd.startsWith("nuevo horario s1") || cmd.startsWith("nhs1")) opcion = 6;
  else if (cmd.startsWith("nuevo horario s2") || cmd.startsWith("nhs2")) opcion = 7;
  else if (cmd.startsWith("nuevo horario s3") || cmd.startsWith("nhs3")) opcion = 8;
  else if (cmd.startsWith("nuevo horario s4") || cmd.startsWith("nhs4")) opcion = 9;
  else if (cmd.startsWith("test")) opcion = 10;
  else if (cmd.startsWith("info")) opcion = 11;
  else if (cmd.startsWith("ayuda") || cmd.startsWith("help")) opcion = 12;
  else if (cmd.startsWith("debug")) opcion = 13;
  else if (cmd.startsWith("delete debug")) opcion = 14;

  else if (cmd.startsWith("activar s1") || cmd.startsWith("s1 on")) opcion = 15;
  else if (cmd.startsWith("activar s2") || cmd.startsWith("s2 on")) opcion = 16;
  else if (cmd.startsWith("activar s3") || cmd.startsWith("s3 on")) opcion = 17;
  else if (cmd.startsWith("activar s4") || cmd.startsWith("s4 on")) opcion = 18;
  else if (cmd.startsWith("consultar activaciones") || cmd.startsWith("slot info")) opcion = 19;

  else if (cmd.startsWith("reset")) opcion = 20;
  else if (cmd.startsWith("hora")) opcion = 21;

  else if (cmd.startsWith("programar s")) {
    // Detecta slot y valores de hora y frecuencia en una sola línea
    int idx = cmd.lastIndexOf('s');
    if (idx >= 0 && idx + 1 < cmd.length()) {
      int s = cmd.charAt(idx + 1) - '0';
      if (s >= 1 && s <= 4) {
        slotSeleccionado = s;
        opcion = 22;
      } else {
        enviarTelegram("⚠️ Slot inválido. Usa programar s1..s4");
      }
    }
  } else if (cmd.startsWith("riegos info")) opcion = 23;
  else if (cmd.startsWith("sethora")) opcion = 24;  // Formato esperado: sethora 14:35:00

  else opcion = 0;


  switch (opcion) {
    case 1:
      {
        respuesta = "🌡 Temp: " + String(temperatura, 1) + "°C\n💧 Hum: " + String(humedad, 1) + "%";
        enviarTelegram(respuesta);
      }
      break;
    case 2:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          time_slot_1 = valor;
          respuesta = "⏱ Tiempo de riego S1 actualizado a " + String(time_slot_1) + " segundos.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para tiempo de riego S1.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 3:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          time_slot_2 = valor;
          respuesta = "⏱ Tiempo de riego S2 actualizado a " + String(time_slot_2) + " segundos.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para tiempo de riego S2.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 4:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          time_slot_3 = valor;
          respuesta = "⏱ Tiempo de riego S3 actualizado a " + String(time_slot_3) + " segundos.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para tiempo de riego S3.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 5:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          time_slot_4 = valor;
          respuesta = "⏱ Tiempo de riego S4 actualizado a " + String(time_slot_4) + " segundos.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para tiempo de riego S4.";
        }
        enviarTelegram(respuesta);
        break;
      }

    // --- Program Slots ---
    case 6:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          program_slot_1 = valor;
          respuesta = "📋 Programacion/horario S1 se actualizo a cada " + String(program_slot_1) + " horas.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para horario S1.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 7:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          program_slot_2 = valor;
          respuesta = "📋 Programacion/horario S2 se actualizo a cada " + String(program_slot_2) + " horas.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para programa relay S2.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 8:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          program_slot_3 = valor;
          respuesta = "📋 Programacion/horario S3 se actualizo a cada " + String(program_slot_3) + " horas.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para programa relay S3.";
        }
        enviarTelegram(respuesta);
        break;
      }
    case 9:
      {
        int espacio = cmd.lastIndexOf(' ');
        int valor = cmd.substring(espacio + 1).toInt();
        if (valor > 0) {
          program_slot_4 = valor;
          respuesta = "📋 Programacion/horario S4 se actualizo a cada " + String(program_slot_4) + " horas.";
          saveSetupEprom();
        } else {
          respuesta = "⚠️ Valor inválido para programa relay S4.";
        }
        enviarTelegram(respuesta);
        break;
      }
      break;
    case 10:
      {
        secuencialTest();
        respuesta = "✅ Activación secuencial completada";
        enviarTelegram(respuesta);
      }
      break;
    case 11:
      {
        respuesta =
          "⏱ Tiempo activacion de riego s1: " + String(time_slot_1) + " seg.\n" + "⏱ Tiempo activacion de riego s2: " + String(time_slot_2) + " seg.\n" + "⏱ Tiempo activacion de riego s3: " + String(time_slot_3) + " seg.\n" + "⏱ Tiempo activacion de riego s4: " + String(time_slot_4) + " seg.\n\n" + "⚙️ Programa riego s1 cada: " + String(program_slot_1) + " horas.\n" + "⚙️ Programa riego s2 cada: " + String(program_slot_2) + " horas.\n" + "⚙️ Programa riego s3 cada: " + String(program_slot_3) + " horas.\n" + "⚙️ Programa riego s4 cada: " + String(program_slot_4) + " horas.";
        enviarTelegram(respuesta);
      }
      break;
    case 12:
      {
        String respuesta =
          "🌱 *Invernator - Guía de Comandos*\n\n"

          "👋 hola\n"
          "💡 Muestra la temperatura 🌡️ y humedad 💧 actual.\n"
          "📝 Ejemplo: hola\n\n"

          "📊 info\n"
          "💡 Muestra los tiempos de activación y programación de cada slot.\n"
          "📝 Ejemplo: info\n\n"

          "⏱ nuevo tiempo de activacion s1 / ntas1\n"
          "💡 Actualiza la frecuencia del slot.\n"
          "💡 s1 = slot 1, s2 = slot 2, s3 = slot 3, s4 = slot 4\n"
          "📝 Ejemplo versión larga: nuevo tiempo de activacion s1 30\n"
          "📝 Ejemplo versión corta: ntas1 30\n\n"

          "🕒 nuevo horario s1 / nhs1\n"
          "💡 Programa la hora de activación del slot.\n"
          "💡 s1 = slot 1, s2 = slot 2, s3 = slot 3, s4 = slot 4\n"
          "📝 Ejemplo versión larga: nuevo horario s1 14:30\n"
          "📝 Ejemplo versión corta: nhs1 14:30\n\n"

          "💡 activar s1 / s1 on\n"
          "💡 Enciende manualmente el slot.\n"
          "💡 s1 = slot 1, s2 = slot 2, s3 = slot 3, s4 = slot 4\n"
          "📝 Ejemplo versión larga: activar s1\n"
          "📝 Ejemplo versión corta: s1 on\n\n"

          "🛠 programar s1\n"
          "💡 Configura slot 1 a las 14:30 con frecuencia cada 6 horas.\n"
          "💡 s1 = slot 1, s2 = slot 2, s3 = slot 3, s4 = slot 4\n"
          "📝 Ejemplo: programar s1 hora 14:30 frecuencia 6\n\n"

          "⏳ sethora 14:35:00\n"
          "💡 Ajusta la hora del ESP.\n"
          "📝 Ejemplo: sethora 14:35:00\n\n"

          "🎉 test\n"
          "💡 Enciende cada slot uno por uno y reporta temperatura 🌡️ y humedad 💧.\n"
          "📝 Ejemplo: test\n\n"

          "🔧 debug\n"
          "💡 Muestra contadores de reinicios y reconexiones Wi-Fi.\n"
          "📝 Ejemplo: debug\n\n"

          "🔧 delete debug\n"
          "💡 Resetea los contadores a 0.\n"
          "📝 Ejemplo: delete debug\n\n"

          "🔄 reset\n"
          "💡 Reinicia el ESP.\n"
          "📝 Ejemplo: reset\n\n"

          "⏰ hora\n"
          "💡 Muestra la hora actual del ESP.\n"
          "📝 Ejemplo: hora\n\n"

          "📌 consultar activaciones / slot info\n"
          "💡 Muestra el estado y programación de cada slot.\n"
          "📝 Ejemplo versión larga: consultar activaciones\n"
          "📝 Ejemplo versión corta: slot info\n\n"

          "💧 riegos info\n"
          "💡 Muestra la programación de riegos y próximos activaciones.\n"
          "📝 Ejemplo: riegos info\n\n"

          "❓ ayuda\n"
          "💡 Muestra esta guía completa para no perderte 😎.\n"
          "📝 Ejemplo: ayuda";
        enviarTelegram(respuesta);
      }
      break;

    case 13:  // mostrar debug
      {
        String respuesta = String("🔧 Debug Info:\n") + "⚡ Contador de reinicios: " + String(contadorResets) + "\n" + "📶 Contador de reconexiones Wi-Fi: " + String(reconexionesWiFi);
        enviarTelegram(respuesta);
      }
      break;

    case 14:  // resetear debug
      {
        contadorResets = 0;
        reconexionesWiFi = 0;
        saveSetupEprom();  // guardar los cambios en EEPROM
        String respuesta = "✅ Contadores de debug reseteados a 0";
        enviarTelegram(respuesta);
      }
      break;
    case 15:
      activarSlot(1);
      //enviarTelegram("✅ Slot 1 activado");
      break;
    case 16:
      activarSlot(2);
      //enviarTelegram("✅ Slot 2 activado");
      break;
    case 17:
      activarSlot(3);
      //enviarTelegram("✅ Slot 3 activado");
      break;
    case 18:
      activarSlot(4);
      //enviarTelegram("✅ Slot 4 activado");
      break;
    case 19:
      //enviarTelegram(consultarTiempoActivacion());
      break;
    case 20:
      enviarTelegram("⚠️ Reiniciando ESP32...");
      reset_esp_status = true;
      saveSetupEprom();
      delay(1000);  // asegurar que el mensaje se envíe
      ESP.restart();
      break;
    case 21:
      {
        String hora = leerHoraRTC();
        enviarTelegram("🕒 Hora RTC: " + hora);
        break;
      }


    case 22:
      {
        int hora = -1;
        int minuto = 0;  // por defecto 0 si no se especifica
        int frecuencia = -1;

        // Buscar las palabras clave "hora" y "frecuencia"
        int posHora = cmd.indexOf("hora");
        int posFreq = cmd.indexOf("frecuencia");

        if (posHora >= 0) {
          // Extrae el texto después de "hora " hasta "frecuencia" o fin de línea
          String horaStr = cmd.substring(posHora + 5, posFreq >= 0 ? posFreq : cmd.length());
          horaStr.trim();

          // Soporte formato HH:MM
          int colonPos = horaStr.indexOf(':');
          if (colonPos >= 0) {
            hora = horaStr.substring(0, colonPos).toInt();
            minuto = horaStr.substring(colonPos + 1).toInt();
          } else {
            hora = horaStr.toInt();
          }
        }

        if (posFreq >= 0) {
          frecuencia = cmd.substring(posFreq + 11).toInt();
        }

        // Validaciones
        if (hora < 0 || hora > 23 || minuto < 0 || minuto > 59) {
          enviarTelegram("⚠️ Hora inválida. Usa: programar s1 hora 3:30 frecuencia 8");
          break;
        }
        if (frecuencia <= 0 || frecuencia > 24) {
          enviarTelegram("⚠️ Frecuencia inválida. Usa: programar s1 hora 3:30 frecuencia 8");
          break;
        }

        // Guardar en variables según slot seleccionado
        switch (slotSeleccionado) {
          case 1:
            hora_inicio_slot_1 = hora;
            minuto_inicio_slot_1 = minuto;
            program_slot_1 = frecuencia;
            slot_iniciado[0] = false;  // reiniciamos la primera activación
            break;
          case 2:
            hora_inicio_slot_2 = hora;
            minuto_inicio_slot_2 = minuto;
            program_slot_2 = frecuencia;
            slot_iniciado[1] = false;  // reiniciamos la primera activación
            break;
          case 3:
            hora_inicio_slot_3 = hora;
            minuto_inicio_slot_3 = minuto;
            program_slot_3 = frecuencia;
            slot_iniciado[2] = false;  // reiniciamos la primera activación
            break;
          case 4:
            hora_inicio_slot_4 = hora;
            minuto_inicio_slot_4 = minuto;
            program_slot_4 = frecuencia;
            slot_iniciado[3] = false;  // reiniciamos la primera activación
            break;
        }

        saveSetupEprom();

        enviarTelegram("✅ Slot " + String(slotSeleccionado) + " programado:\n🕒 Hora inicial: "
                       + String(hora) + ":" + (minuto < 10 ? "0" + String(minuto) : String(minuto)) + "\n⏱ Frecuencia: cada " + String(frecuencia) + "h");

        // Reset slotSeleccionado
        slotSeleccionado = 0;
        break;
      }

    case 23:
      {
        String mensaje = "📅 *Programación de Riego:*\n\n";

        for (int i = 1; i <= 4; i++) {
          int hInicio = 0, mInicio = 0, freq = 0;
          int hProx = 0, mProx = 0;

          switch (i) {
            case 1:
              hInicio = hora_inicio_slot_1;
              mInicio = minuto_inicio_slot_1;
              freq = program_slot_1;
              hProx = hora_temporal_slot_1;
              mProx = minuto_temporal_slot_1;
              break;
            case 2:
              hInicio = hora_inicio_slot_2;
              mInicio = minuto_inicio_slot_2;
              freq = program_slot_2;
              hProx = hora_temporal_slot_2;
              mProx = minuto_temporal_slot_2;
              break;
            case 3:
              hInicio = hora_inicio_slot_3;
              mInicio = minuto_inicio_slot_3;
              freq = program_slot_3;
              hProx = hora_temporal_slot_3;
              mProx = minuto_temporal_slot_3;
              break;
            case 4:
              hInicio = hora_inicio_slot_4;
              mInicio = minuto_inicio_slot_4;
              freq = program_slot_4;
              hProx = hora_temporal_slot_4;
              mProx = minuto_temporal_slot_4;
              break;
          }

          if (freq > 0) {
            mensaje += "🔹 *Slot " + String(i) + "*\n";
            mensaje += "🕒 Inicio: " + String(hInicio) + ":" + (mInicio < 10 ? "0" + String(mInicio) : String(mInicio)) + "\n";
            mensaje += "⏱ Frecuencia: cada " + String(freq) + "h\n";
            mensaje += "➡️ Próximo riego: " + String(hProx) + ":" + (mProx < 10 ? "0" + String(mProx) : String(mProx)) + "\n\n";
          } else {
            mensaje += "🔹 *Slot " + String(i) + "*\n(No programado)\n\n";
          }
        }

        enviarTelegram(mensaje);
        break;
      }
    case 24:
      {
        // Formato esperado: sethora 14:35:00
        int h = -1, m = -1, s = -1;
        if (sscanf(cmd.c_str(), "sethora %d:%d:%d", &h, &m, &s) == 3) {
          if (h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60) {
            ajustarRTC(h, m, s);
            enviarTelegram("✅ Hora RTC actualizada a " + String(h) + ":" + String(m) + ":" + String(s));
          } else {
            enviarTelegram("⚠️ Formato inválido. Usa: sethora HH:MM:SS");
          }
        } else {
          enviarTelegram("⚠️ Formato inválido. Usa: sethora HH:MM:SS");
        }
        break;
      }

    default:
      // --- comando no reconocido ---
      respuesta = "⚠️ Comando no reconocido. Escribe 'ayuda'.";
      enviarTelegram(respuesta);
      break;
  }
}
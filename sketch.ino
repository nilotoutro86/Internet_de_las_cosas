#include <SoftwareSerial.h>

// Pines según Figura 3 de la guía: D2 = RX (verde), D3 = TX (azul)
const uint8_t PIN_ESP_RX = 2;
const uint8_t PIN_ESP_TX = 3;
const uint8_t PIN_SENSOR = A0;
const uint8_t PIN_LED_OK = 8;
const uint8_t PIN_LED_ERR = 9;

SoftwareSerial espSerial(PIN_ESP_RX, PIN_ESP_TX);

enum EstadoWiFi {
  ST_TEST_AT,
  ST_SET_MODE,
  ST_JOIN_WIFI,
  ST_GET_IP,
  ST_ESPERA_CICLO,
  ST_TCP_CONNECT,
  ST_TCP_SEND_LEN,
  ST_TCP_SEND_DATA
};

EstadoWiFi estadoActual = ST_TEST_AT;
String bufferRX = "";
String ipAsignada = "0.0.0.0";
String payloadHTTP = "";
String tipoEnvioActual = "TX_PERIODICO_IP";

unsigned long tEstadoInicio = 0;
unsigned long tUltimoEnvio = 0;
unsigned long tUltimoMuestreo = 0;
unsigned long tInicioTransaccion = 0;

uint32_t paquetesEnviados = 0;
bool comandoEnviado = false;
bool alertaActiva = false;
float tempActualC = 0.0;
float tempUltimaReportada = -10.0;

const unsigned long TIMEOUT_AT_MS = 3000;
const unsigned long PERIODO_TELEMETRIA_MS = 5000;
const unsigned long PERIODO_MUESTREO_MS = 250;
const float UMBRAL_ALERTA_C = 35.0;

void cambiarEstado(EstadoWiFi nuevo) {
  estadoActual = nuevo;
  comandoEnviado = false;
  bufferRX = "";
  tEstadoInicio = millis();
}

void extraerIP(const String &trama) {
  int idx = trama.indexOf("STAIP,\"");
  if (idx != -1) {
    int inicio = idx + 7;
    int fin = trama.indexOf("\"", inicio);
    if (fin != -1) {
      ipAsignada = trama.substring(inicio, fin);
    }
  }
}

void actualizarSensorYAlertas() {
  if (millis() - tUltimoMuestreo < PERIODO_MUESTREO_MS) return;
  tUltimoMuestreo = millis();

  int lecturaADC = analogRead(PIN_SENSOR);
  tempActualC = (lecturaADC * 50.0) / 1023.0;

  // Reportar en tiempo real al girar el potenciómetro (>= 0.5 °C de cambio)
  if (abs(tempActualC - tempUltimaReportada) >= 0.5) {
    tempUltimaReportada = tempActualC;
    Serial.print(millis() / 1000);
    Serial.print(F(",LECTURA_POT,"));
    Serial.print(ipAsignada);
    Serial.print(F(","));
    Serial.print(lecturaADC);
    Serial.print(F(","));
    Serial.print(tempActualC, 1);
    Serial.print(F(",0,"));
    Serial.println(paquetesEnviados);
  }

  // Evaluar umbral de alerta térmica
  bool superaUmbral = (tempActualC > UMBRAL_ALERTA_C);
  if (superaUmbral && !alertaActiva) {
    alertaActiva = true;
    digitalWrite(PIN_LED_ERR, HIGH);
    // Disparar envío inmediato por IP si el módulo está listo en espera
    if (estadoActual == ST_ESPERA_CICLO) {
      tipoEnvioActual = "ALERTA_TEMP_IP";
      tUltimoEnvio = millis();
      tInicioTransaccion = millis();
      cambiarEstado(ST_TCP_CONNECT);
    }
  } else if (!superaUmbral && alertaActiva) {
    alertaActiva = false;
    digitalWrite(PIN_LED_ERR, LOW);
  }
}

void setup() {
  pinMode(PIN_LED_OK, OUTPUT);
  pinMode(PIN_LED_ERR, OUTPUT);
  digitalWrite(PIN_LED_OK, LOW);
  digitalWrite(PIN_LED_ERR, LOW);

  Serial.begin(115200);
  espSerial.begin(9600);

  Serial.println(F("Tiempo_s,Evento,IP_Local,ADC,Temp_C,Latencia_IP_ms,Paquetes_OK"));
  tEstadoInicio = millis();
}

void loop() {
  // Muestreo continuo del potenciómetro sin bloquear la máquina de estados Wi-Fi
  actualizarSensorYAlertas();

  while (espSerial.available() > 0) {
    char c = (char)espSerial.read();
    bufferRX += c;
  }

  // Control de Timeout no bloqueante
  if (estadoActual != ST_ESPERA_CICLO && (millis() - tEstadoInicio > TIMEOUT_AT_MS)) {
    digitalWrite(PIN_LED_OK, LOW);
    digitalWrite(PIN_LED_ERR, HIGH);
    Serial.print(millis() / 1000);
    Serial.println(F(",TIMEOUT_RETRY,0.0.0.0,0,0.0,0,0"));
    cambiarEstado(ST_TEST_AT);
    return;
  }

  switch (estadoActual) {
    case ST_TEST_AT:
      if (!comandoEnviado) {
        espSerial.println(F("AT"));
        comandoEnviado = true;
      } else if (bufferRX.indexOf("OK") != -1) {
        if (!alertaActiva) digitalWrite(PIN_LED_ERR, LOW);
        cambiarEstado(ST_SET_MODE);
      }
      break;

    case ST_SET_MODE:
      if (!comandoEnviado) {
        espSerial.println(F("AT+CWMODE=1"));
        comandoEnviado = true;
      } else if (bufferRX.indexOf("OK") != -1) {
        cambiarEstado(ST_JOIN_WIFI);
      }
      break;

    case ST_JOIN_WIFI:
      if (!comandoEnviado) {
        espSerial.println(F("AT+CWJAP=\"Wokwi-GUEST\",\"\""));
        comandoEnviado = true;
      } else if (bufferRX.indexOf("WIFI GOT IP") != -1 && bufferRX.indexOf("OK") != -1) {
        cambiarEstado(ST_GET_IP);
      }
      break;

    case ST_GET_IP:
      if (!comandoEnviado) {
        espSerial.println(F("AT+CIFSR"));
        comandoEnviado = true;
      } else if (bufferRX.indexOf("OK") != -1) {
        extraerIP(bufferRX);
        digitalWrite(PIN_LED_OK, HIGH);
        Serial.print(millis() / 1000);
        Serial.print(F(",WIFI_IP_ASIGNADA,"));
        Serial.print(ipAsignada);
        Serial.println(F(",0,0.0,0,0"));
        tUltimoEnvio = millis() - PERIODO_TELEMETRIA_MS;
        cambiarEstado(ST_ESPERA_CICLO);
      }
      break;

    case ST_ESPERA_CICLO:
      if (millis() - tUltimoEnvio >= PERIODO_TELEMETRIA_MS) {
        tipoEnvioActual = alertaActiva ? "ALERTA_TEMP_IP" : "TX_PERIODICO_IP";
        tUltimoEnvio = millis();
        tInicioTransaccion = millis();
        cambiarEstado(ST_TCP_CONNECT);
      }
      break;

    case ST_TCP_CONNECT:
      if (!comandoEnviado) {
        espSerial.println(F("AT+CIPSTART=\"TCP\",\"184.106.153.149\",80"));
        comandoEnviado = true;
      } else if (bufferRX.indexOf("CONNECT") != -1 && bufferRX.indexOf("OK") != -1) {
        cambiarEstado(ST_TCP_SEND_LEN);
      }
      break;

    case ST_TCP_SEND_LEN:
      if (!comandoEnviado) {
        int lecturaADC = analogRead(PIN_SENSOR);
        tempActualC = (lecturaADC * 50.0) / 1023.0;
        String estadoStr = (tempActualC > UMBRAL_ALERTA_C) ? "ALERTA" : "NORMAL";
        String json = "{\"nodo\":\"UNO_01\",\"ip\":\"" + ipAsignada +
                      "\",\"temp\":" + String(tempActualC, 1) +
                      ",\"estado\":\"" + estadoStr + "\"}";
        payloadHTTP = "POST /update HTTP/1.1\r\nHost: 184.106.153.149\r\nContent-Length: " +
                      String(json.length()) + "\r\n\r\n" + json;

        espSerial.print(F("AT+CIPSEND="));
        espSerial.println(payloadHTTP.length());
        comandoEnviado = true;
      } else if (bufferRX.indexOf(">") != -1) {
        cambiarEstado(ST_TCP_SEND_DATA);
      }
      break;

    case ST_TCP_SEND_DATA:
      if (!comandoEnviado) {
        espSerial.print(payloadHTTP);
        comandoEnviado = true;
      } else if (bufferRX.indexOf("200 OK") != -1) {
        unsigned long latenciaIP = millis() - tInicioTransaccion;
        paquetesEnviados++;
        int lecturaADC = analogRead(PIN_SENSOR);
        tempActualC = (lecturaADC * 50.0) / 1023.0;

        Serial.print(millis() / 1000);
        Serial.print(F(","));
        Serial.print(tipoEnvioActual);
        Serial.print(F(","));
        Serial.print(ipAsignada);
        Serial.print(F(","));
        Serial.print(lecturaADC);
        Serial.print(F(","));
        Serial.print(tempActualC, 1);
        Serial.print(F(","));
        Serial.print(latenciaIP);
        Serial.print(F(","));
        Serial.println(paquetesEnviados);

        cambiarEstado(ST_ESPERA_CICLO);
      }
      break;
  }
}
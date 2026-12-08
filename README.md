# 🌐 Nodo IoT con ATmega328P y Conectividad Wi-Fi ESP8266 (ENTREGA-3)

[![Simulación Wokwi](https://img.shields.io/badge/Simulador-Wokwi-2ea44f?style=for-the-badge)](https://wokwi.com/projects/482843918371428353)
[![Rama GitHub](https://img.shields.io/badge/Rama-ENTREGA--3-0366d6?style=for-the-badge)](https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3)
[![Plataforma](https://img.shields.io/badge/Hardware-Arduino%20Uno%20%2B%20ESP8266-ff9800?style=for-the-badge)](https://www.arduino.cc/)

Implementación y validación experimental de un nodo IoT basado en **Arduino Uno (ATmega328P @ 16 MHz)** con módulo **Wi-Fi ESP8266** (`SoftwareSerial` en `D2`/`D3`), adquisición analógica en `A0`, indicadores LED en `D8`/`D9` y telemetría/alerta sobre **IPv4**, desarrollado para el módulo **Internet de las Cosas** en la **Institución Universitaria Politécnico Grancolombiano**.

## 👥 Autores
- Luis Ángel Beltrán Rodríguez (`lanbeltranr@poligran.edu.co`)
- Miguel Ángel Borray Rivera (`mborray@poligran.edu.co`)
- Nicolas Alejandro Bohorquez Gross (`nbohorquezgross@poligran.edu.co`)

*Facultad de Ingeniería, Diseño e Innovación — Ingeniería de Software*

## 🔗 Enlaces del Proyecto
- **Simulación interactiva en Wokwi:** https://wokwi.com/projects/482843918371428353
- **Repositorio y rama de entrega:** https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3

## 🔌 Distribución de Pines y Señales

| Subsistema | Pin Arduino Uno | Canal VCD | Función |
| :--- | :---: | :---: | :--- |
| `PIN_ESP_RX` | `D2` | `D0` | Recepción serial por software (`9600 bps`) |
| `PIN_ESP_TX` | `D3` | `D1` | Transmisión serial por software (`9600 bps`) |
| `PIN_SENSOR` | `A0` | — | Lectura analógica 10 bits ($0,0\,^\circ\text{C}$ a $50,0\,^\circ\text{C}$) |
| `PIN_LED_OK` | `D8` | `D2` | LED verde (`220 Ω`): enlace IPv4 activo (`192.168.1.105`) |
| `PIN_LED_ERR` | `D9` | `D3` | LED rojo (`220 Ω`): alerta térmica crítica ($T > 40,0\,^\circ\text{C}$) |

## 📂 Organización del Repositorio
- `sketch.ino`: Firmware no bloqueante (`millis()`) con máquina de estados y disparo `ALERTA_TEMP_IP`.
- `diagram.json` y `wokwi.toml`: Topología del circuito y configuración de simulación en Wokwi.
- `esp8266.chip.json` y `esp8266.chip.c`: Definición y simulación del transceptor Wi-Fi ESP8266.
- `datos/telemetria_ipv4.csv`: Registro de eventos, lecturas ADC/temperatura y latencias (`316--317 ms`).
- `evidencias/`: Trazas digitales (`wokwi-logic.vcd`) y figuras del artículo IEEE.

## ▶️ Cómo Ejecutar la Simulación
1. Abre el proyecto directamente en [Wokwi](https://wokwi.com/projects/482843918371428353) o descarga los archivos de la rama `ENTREGA-3`.
2. Inicia la simulación y observa en el Monitor Serial la asignación de IP (`192.168.1.105`) y la activación de `PIN_LED_OK` (`D8`).
3. Gira el potenciómetro en `A0` para variar la temperatura simulada y comprobar los eventos `LECTURA_POT`, `TX_PERIODICO_IP` y `ALERTA_TEMP_IP` (`T > 40,0 °C`).

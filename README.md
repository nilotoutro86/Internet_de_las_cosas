# 🌐 Nodo IoT con ATmega328P y Conectividad Wi-Fi ESP8266 (ENTREGA-3)

[![GitHub](https://img.shields.io/badge/Repositorio-Internet__de__las__cosas-0366d6?style=for-the-badge)](https://github.com/nilotoutro86/Internet_de_las_cosas)
[![Rama](https://img.shields.io/badge/Rama-ENTREGA--3-2ea44f?style=for-the-badge)](https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3)
[![Wokwi](https://img.shields.io/badge/Simulación-Wokwi-ff9800?style=for-the-badge)](https://wokwi.com/projects/482843918371428353)
[![Artículo IEEE](https://img.shields.io/badge/Documento-Artículo%20IEEE-b31b1b?style=for-the-badge)](PEGAR_AQUI_EL_LINK_DEL_TRABAJO_IEEE)

Proyecto del módulo **Internet de las Cosas** (**Politécnico Grancolombiano**) correspondiente a la implementación y validación experimental de un nodo embebido con **Arduino Uno (ATmega328P)** y módulo **Wi-Fi ESP8266** para adquisición analógica (`A0`) y telemetría/alertas sobre **IPv4**.

## 👥 Autores
- **Luis Ángel Beltrán Rodríguez** — `lanbeltranr@poligran.edu.co`
- **Miguel Ángel Borray Rivera** — `mborray@poligran.edu.co`
- **Nicolas Alejandro Bohorquez Gross** — `nbohorquezgross@poligran.edu.co`

*Facultad de Ingeniería, Diseño e Innovación — Ingeniería de Software*

## 🔗 Enlaces del Proyecto
- **Artículo Técnico (Formato IEEE):** [Consultar documento IEEE](https://github.com/nilotoutro86/Internet_de_las_cosas/blob/ENTREGA-3/Documento%20Entrega.pdf)
- **Simulación Interactiva en Wokwi:** https://wokwi.com/projects/482843918371428353
- **Repositorio Principal en GitHub:** https://github.com/nilotoutro86/Internet_de_las_cosas
- **Rama de esta Entrega:** https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3

## 🔌 Conexiones del Circuito

| Elemento | Pin Arduino Uno | Función |
| :--- | :---: | :--- |
| `PIN_ESP_RX` | `D2` | Recepción serial por software (`9600 bps`) |
| `PIN_ESP_TX` | `D3` | Transmisión serial por software (`9600 bps`) |
| `PIN_SENSOR` | `A0` | Potenciómetro / sensor analógico ($0,0\,^\circ\text{C}$ a $50,0\,^\circ\text{C}$) |
| `PIN_LED_OK` | `D8` | LED verde (`220 Ω`): conexión de red / IPv4 asignada (`192.168.1.105`) |
| `PIN_LED_ERR` | `D9` | LED rojo (`220 Ω`): alerta térmica ($T > 40,0\,^\circ\text{C}$) o error |

## 📂 Contenido del Repositorio
- `sketch.ino`: Firmware no bloqueante (`millis()`) con máquina de estados y disparo `ALERTA_TEMP_IP`.
- `diagram.json` y `wokwi.toml`: Estructura del circuito y configuración de simulación en Wokwi.
- `esp8266.chip.json` y `esp8266.chip.c`: Chip personalizado del módulo Wi-Fi ESP8266.
- `datos/telemetria_ipv4.csv`: Registro cronológico de eventos, valores ADC/temperatura y latencias (`316--317 ms`).
- `evidencias/`: Capturas de pantalla de la simulación y gráficas del artículo IEEE.

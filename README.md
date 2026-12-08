# Sistema Embebido de Control Bluetooth-Serial con Parada de Emergencia Determinística (ENTREGA-3)

Implementación en **Arduino Uno Rev3 (ATmega328P @ 16 MHz)** simulada en **Wokwi** con arquitectura no bloqueante (`millis()` + interrupción externa `INT0`) e instrumentación mediante analizador lógico de 4 canales (`wokwi-logic.vcd`).

## Autores
- Luis Ángel Beltrán Rodríguez
- Miguel Ángel Borray Rivera
- Nicolas Alejandro Bohorquez Gross  
*Ingeniería de Software — Institución Universitaria Politécnico Grancolombiano*

## Distribución de Pines
| Pin Arduino | Componente / Señal | Canal Analizador Lógico |
| :--- | :--- | :--- |
| `D0 (RX)` | Recepción serial UART / Bluetooth SPP (9600 bps, 8N1) | `D0` (CH0) |
| `D2 (INT0)` | Pulsador Parada de Emergencia (`INPUT_PULLUP`, `FALLING`) | `D1` (CH1) |
| `D8` | Actuador principal (LED verde + resistencia 220 Ω) | `D2` (CH2) |
| `D9` | Alarma visual de emergencia (LED rojo + resistencia 220 Ω) | `D3` (CH3) |

## Comandos Seriales
- `A` o `1`: Activa el actuador principal (`D8 = HIGH`).
- `B` o `0`: Apaga el actuador principal (`D8 = LOW`).
- `R` o `r`: Restablece el sistema tras una parada de emergencia (`D9 = LOW`).

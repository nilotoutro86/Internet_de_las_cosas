# 🌐 Internet de las Cosas (IoT) — Repositorio General

[![Institución](https://img.shields.io/badge/Politécnico%20Grancolombiano-Ingeniería%20de%20Software-003366?style=for-the-badge)](https://www.poli.edu.co/)
[![Repositorio](https://img.shields.io/badge/GitHub-Internet__de__las__cosas-24292e?style=for-the-badge&logo=github)](https://github.com/nilotoutro86/Internet_de_las_cosas)
[![Entrega Final](https://img.shields.io/badge/Rama%20Activa-ENTREGA--3-2ea44f?style=for-the-badge)](https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3)
[![Simulación](https://img.shields.io/badge/Simulador-Wokwi-ff9800?style=for-the-badge)](https://wokwi.com/projects/482843918371428353)

Repositorio académico del módulo teórico-práctico **Internet de las Cosas (IoT)** de la **Facultad de Ingeniería, Diseño e Innovación** (**Politécnico Grancolombiano**). Aquí se centralizan los prototipos embebidos, simulaciones electrónicas, registros experimentales y artículos técnicos en formato IEEE desarrollados durante el curso.

---

## 👥 Equipo de Trabajo
Luis Ángel Beltrán Rodríguez (lanbeltranr@poligran.edu.co)
Miguel Ángel Borray Rivera (mborray@poligran.edu.co)
Nicolas Alejandro Bohorquez Gross (nbohorquezgross@poligran.edu.co)

---

## 📖 Fundamentos y Ecosistema IoT Abordados
De acuerdo con el modelo de referencia de la **UIT-T (Recomendación Y.2060)**, el Internet de las Cosas articula objetos físicos con tecnologías embebidas para censar, comunicar e interactuar con el entorno mediante cuatro pilares (**personas, objetos, datos y procesos**) y tres capas funcionales:

1. **Capa de Dispositivos ("Cosas"):** Sensores, actuadores y sistemas embebidos (microcontroladores AVR/ATmega328P en plataformas Arduino) encargados de la adquisición de variables físicas.
2. **Capa de Red y Transmisión de Datos:** Pasarelas y protocolos de comunicación inalámbrica y cableada (**Wi-Fi, Bluetooth, LoRaWAN, Zigbee, NFC, SigFox, 6LoWPAN**) sobre direccionamiento IP.
3. **Capa de Nube y Análisis de Datos:** Procesamiento descriptivo, preventivo, prescriptivo y proactivo para la visualización, monitoreo y generación de alertas en dominios como industria, ciudades inteligentes, control ambiental, salud, *smart home* y agricultura inteligente.

---

## 🗂️ Estructura de Entregas y Ramas del Repositorio

El desarrollo del proyecto se organiza progresivamente en tres entregas académicas:

| Entrega | Semana | Enfoque Técnico | Recurso / Rama |
| :--- | :---: | :--- | :--- |
| **Entrega 1** | Semana 3 | Estado del arte de la plataforma Arduino, comparativa de simuladores electrónicos y monitoreo básico de variables. | Documentación base (`main`) |
| **Entrega 2** | Semana 5 | Diseño y simulación de enlace serial y comunicación inalámbrica por **Bluetooth** con Arduino Uno. | Arquitectura serial / Bluetooth | (https://github.com/nickbohorquez/DispositivoComunicacionBluetooth/tree/poligran-arduino-bluetooth-serial)
| **Entrega 3 (Final)** | Semana 7 | Nodo IoT con **ATmega328P + módulo Wi-Fi ESP8266**, adquisición analógica (`A0`) y telemetría/alertas sobre **IPv4**. | [Rama `ENTREGA-3`](https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3) · [Simulación Wokwi](https://wokwi.com/projects/482843918371428353) |

---

## 🚀 Acceso Rápido a la Entrega Final (`ENTREGA-3`)

* **Código fuente, circuito y evidencias en GitHub:** https://github.com/nilotoutro86/Internet_de_las_cosas/tree/ENTREGA-3
* **Simulación interactiva en Wokwi:** https://wokwi.com/projects/482843918371428353

### Cómo revisar el proyecto en GitHub
1. En la parte superior izquierda del repositorio, haz clic en el selector de ramas (**`main`**) y cambia a **`ENTREGA-3`**.
2. Consulta el archivo `sketch.ino` para revisar la máquina de estados no bloqueante (`millis()`), `diagram.json` para la topología del circuito y la carpeta `datos/` para los registros CSV de telemetría IPv4.
3. Abre el enlace de **Wokwi** para ejecutar la simulación en tiempo real en el navegador sin necesidad de instalar software adicional.

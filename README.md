<div align="center">

# 📡 ESP32 BLE · Panel de control web

### Controla tu ESP32 por Bluetooth **desde una página web** — sin instalar apps 🚀

![ESP32](https://img.shields.io/badge/ESP32-BLE-22d3ee?style=for-the-badge&logo=espressif&logoColor=white)
![Web Bluetooth](https://img.shields.io/badge/Web-Bluetooth-3b82f6?style=for-the-badge&logo=googlechrome&logoColor=white)
![PWA](https://img.shields.io/badge/PWA-Instalable-34d399?style=for-the-badge&logo=pwa&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)

🌡️ Temperatura · 🧭 Presión · ⛰️ Altura · 💧 Humedad · 💡 LED con brillo

**[▶️ Abrir la página](https://TU-USUARIO.github.io/TU-REPOSITORIO/)** · **[📺 Ver el video](https://www.youtube.com/@PicaioVideos)**

</div>

---

## ✨ ¿Qué hace?

Un **ESP32** lee un sensor **BME280** y lo envía por **Bluetooth Low Energy (BLE)** a una página web.
Desde la misma página enciendes el LED de la placa y controlas su brillo.

| | |
|---|---|
| 🔌 **Sin apps** | Abres un enlace, tocas **Conectar** y listo |
| 📈 **Gráfica en tiempo real** | Toca una tarjeta para ver esa variable |
| 💡 **Control del LED** | Encender / apagar y brillo PWM |
| ⛰️ **Altímetro relativo** | Botón para poner la altura en 0 m |
| 📲 **Instalable (PWA)** | Queda como app con ícono y funciona **sin internet** |
| 🧩 **Cualquier ESP32** | Clásico, C3, S3 o C6 (todos tienen BLE) |

---

## 🛠️ Materiales

- 🟦 ESP32 clásico (DevKit) — o ESP32-C3 / S3 / C6
- 🟪 Sensor **BME280** (I2C)
- 🔌 Cable USB
- 🧵 4 cables dupont

---

## 🔗 Conexiones

| BME280 | ESP32 | |
|:---:|:---:|---|
| 🔴 **VCC** | **3.3V** | ⚠️ No uses 5 V si tu módulo no trae regulador |
| ⚫ **GND** | **GND** | |
| 🟡 **SCL** | **GPIO22** | |
| 🔵 **SDA** | **GPIO21** | |
| CSB / SDO | sin conectar | Dirección I2C `0x76` (el código prueba también `0x77`) |

> 💡 **ESP32-C3 SuperMini:** cambia en el sketch `LED_PIN 8`, `SDA_PIN 8`, `SCL_PIN 9`.

---

## 🚀 Cómo usarlo

### 1️⃣ Sube el código al ESP32

1. Instala el core **ESP32** en el Arduino IDE.
2. Instala la librería **Adafruit BME280 Library** (con sus dependencias: *Adafruit Unified Sensor* y *Adafruit BusIO*).
3. Abre `ESP32_BLE_BME280.ino` y súbelo.
4. En el monitor serie (115200 baudios) verás las lecturas.

### 2️⃣ Publica la página (GitHub Pages)

1. Haz un **fork** o sube estos archivos a un repositorio público.
2. Ve a **Settings → Pages → Branch: `main` / `(root)` → Save**.
3. En un minuto tendrás tu enlace: `https://tu-usuario.github.io/tu-repositorio/`

> 🔒 Web Bluetooth **solo funciona por HTTPS**, por eso usamos GitHub Pages.

### 3️⃣ Conéctate

Abre el enlace → toca **Conectar** → elige **ESP32-BME280** → ¡listo! 🎉

---

## 📱 ¿Dónde funciona?

| Dispositivo | Navegador | Estado |
|---|---|:---:|
| 🤖 Android | Chrome / Edge | ✅ Instalable y sin internet |
| 💻 Windows / Mac / Linux | Chrome / Edge | ✅ Instalable |
| 🍎 iPhone | Safari / Chrome | ❌ Apple no soporta Web Bluetooth |
| 🍎 iPhone | **[Bluefy](https://apps.apple.com/app/id1492822055)** (gratis) | ✅ Abre el mismo enlace ahí |
| 🦊 Firefox | — | ❌ |

### 📲 Instalarla como app

- **Android:** menú ⋮ → *Instalar app* / *Agregar a pantalla principal*
- **PC:** botón **Instalar app** de la página (o el ícono en la barra de direcciones)

Después se abre desde su ícono, en pantalla completa y **sin internet** (el Bluetooth no lo necesita).

---

## 📡 Protocolo BLE

Todo es **texto plano**, fácil de usar desde la web, Kodular o nRF Connect.

| Característica | UUID | Tipo | Contenido |
|---|---|:---:|---|
| 🧱 Servicio | `7a1e0001-4b2c-4d6e-9f10-a1b2c3d4e5f6` | — | — |
| 📤 **DATA** | `7a1e0002-4b2c-4d6e-9f10-a1b2c3d4e5f6` | `notify` | `"temp,presion,altura,humedad"` → `25.31,887.42,0.35,61.2` |
| 📥 **CMD** | `7a1e0003-4b2c-4d6e-9f10-a1b2c3d4e5f6` | `write` | Comandos de abajo 👇 |

| Comando | Acción |
|:---:|---|
| `L1` / `L0` | 💡 Enciende / apaga el LED |
| `P0` … `P255` | 🔆 Brillo del LED |
| `Z` | ⛰️ La altura actual pasa a ser 0 m |

> ⚠️ Si cambias un UUID en el sketch, cámbialo **igual** en `index.html`.

---

## 📂 Archivos

```
📁 repositorio
├── 📄 index.html              → La página (HTML + CSS + JavaScript)
├── 📄 manifest.json           → Datos para instalarla como app
├── 📄 sw.js                   → Service worker (funciona sin internet)
├── 📁 icons/                  → Íconos de la app
└── 📄 ESP32_BLE_BME280.ino    → Código del ESP32
```

---

## 🩺 Problemas comunes

| Síntoma | Solución |
|---|---|
| 🔍 *"No se encontraron dispositivos"* | Revisa que el ESP32 esté encendido con el código subido y que el Bluetooth del equipo esté activo |
| 🚫 *"Este navegador no soporta Web Bluetooth"* | Usa Chrome o Edge (en iPhone, Bluefy) y abre la página por `https://` |
| ❓ Sale `ERR` / *no detecta el BME280* | Revisa SDA/SCL y que esté a 3.3 V; prueba con un escáner I2C |
| 🔢 La altura sale `NaN` | Usa la última versión del sketch (espera una lectura válida al arrancar) |
| 📵 Android no encuentra nada | Acepta el permiso de *dispositivos cercanos* / ubicación para Chrome |
| 🔄 No veo los cambios de la página | Sube la versión en `sw.js` (`esp32-ble-v2` → `v3`) |

---

<div align="center">

### 🎥 Hecho para el canal **[@PicaioVideos](https://www.youtube.com/@PicaioVideos)**

Si te sirvió, ⭐ dale una estrella al repo y 🔔 suscríbete

</div>

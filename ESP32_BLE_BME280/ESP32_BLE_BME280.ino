/*
  ESP32 + BME280 + LED controlados por Bluetooth (BLE) desde una página web
  -------------------------------------------------------------------------
  Canal: @PicaioVideos

  Placa:   ESP32 clásico (DevKit). El mismo código sirve en ESP32-C3/S3/C6
           cambiando los pines de abajo.
  Librería: "Adafruit BME280 Library" (instalar con sus dependencias:
            Adafruit Unified Sensor y Adafruit BusIO).
            La librería BLE ya viene incluida con el core del ESP32.

  Conexiones BME280 -> ESP32
    VCC -> 3.3V
    GND -> GND
    SDA -> GPIO21
    SCL -> GPIO22

  Protocolo (texto plano, fácil de usar desde la web o desde Kodular)
    DATA (notify): "temperatura,presion,altura,humedad"   ej: "25.31,887.42,0.35,61.20"
                   "ERR" si el sensor no se detectó
    CMD  (write):  "L1" / "L0"   -> LED encendido / apagado
                   "P0".."P255"  -> brillo del LED (PWM)
                   "Z"           -> la altura actual pasa a ser 0 m
*/

#include <Wire.h>
#include <Adafruit_BME280.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ---------- Configuración ----------
#define NOMBRE_BLE "ESP32-BME280"

#define LED_PIN 2      // LED integrado del ESP32 DevKit (en la C3 SuperMini es el 8)
#define SDA_PIN 21     // en la C3 SuperMini: 8
#define SCL_PIN 22     // en la C3 SuperMini: 9

#define SERVICE_UUID "7a1e0001-4b2c-4d6e-9f10-a1b2c3d4e5f6"
#define DATA_UUID    "7a1e0002-4b2c-4d6e-9f10-a1b2c3d4e5f6"
#define CMD_UUID     "7a1e0003-4b2c-4d6e-9f10-a1b2c3d4e5f6"

#define PERIODO_ENVIO_MS 200   // 5 lecturas por segundo

// ---------- Variables ----------
Adafruit_BME280 bme;
bool sensorOK = false;

BLECharacteristic* dataChar = nullptr;
volatile bool conectado = false;

volatile bool ledEncendido = false;
volatile int  brillo = 128;
volatile bool cambioLED = true;
volatile bool pedirCero = false;

float presionRef = 1013.25;   // presión de referencia para la altura (hPa)
float alturaFiltrada = 0;
unsigned long ultimoEnvio = 0;

// ---------- Callbacks BLE ----------
class ServidorCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* servidor) {
    conectado = true;
    Serial.println("Cliente conectado");
  }
  void onDisconnect(BLEServer* servidor) {
    conectado = false;
    Serial.println("Cliente desconectado, anunciando de nuevo...");
    BLEDevice::startAdvertising();
  }
};

class ComandoCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* c) {
    // c_str() funciona tanto en el core 2.x (std::string) como en el 3.x (String)
    String cmd = String(c->getValue().c_str());
    cmd.trim();
    if (cmd.length() == 0) return;

    Serial.print("Comando: ");
    Serial.println(cmd);

    char tipo = cmd.charAt(0);
    int valor = cmd.substring(1).toInt();

    switch (tipo) {
      case 'L': ledEncendido = (valor == 1);        cambioLED = true; break;
      case 'P': brillo = constrain(valor, 0, 255);  cambioLED = true; break;
      case 'Z': pedirCero = true;                                     break;
    }
  }
};

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0);

  // Sensor: probamos las dos direcciones posibles
  Wire.begin(SDA_PIN, SCL_PIN);
  sensorOK = bme.begin(0x76, &Wire) || bme.begin(0x77, &Wire);

  if (sensorOK) {
    bme.setSampling(Adafruit_BME280::MODE_NORMAL,
                    Adafruit_BME280::SAMPLING_X2,    // temperatura
                    Adafruit_BME280::SAMPLING_X16,   // presión
                    Adafruit_BME280::SAMPLING_X1,    // humedad
                    Adafruit_BME280::FILTER_X4,
                    Adafruit_BME280::STANDBY_MS_0_5);
    delay(100);
    presionRef = bme.readPressure() / 100.0;  // al arrancar, la altura empieza en 0 m
    Serial.println("BME280 listo");
  } else {
    Serial.println("No se encontró el BME280: revisa cables y dirección I2C");
  }

  // BLE
  BLEDevice::init(NOMBRE_BLE);
  BLEServer* servidor = BLEDevice::createServer();
  servidor->setCallbacks(new ServidorCallbacks());

  BLEService* servicio = servidor->createService(SERVICE_UUID);

  dataChar = servicio->createCharacteristic(
      DATA_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  dataChar->addDescriptor(new BLE2902());

  BLECharacteristic* cmdChar = servicio->createCharacteristic(
      CMD_UUID,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  cmdChar->setCallbacks(new ComandoCallbacks());

  servicio->start();

  BLEAdvertising* anuncio = BLEDevice::getAdvertising();
  anuncio->addServiceUUID(SERVICE_UUID);
  anuncio->setScanResponse(true);
  BLEDevice::startAdvertising();

  Serial.println("Esperando conexión BLE como " NOMBRE_BLE);
}

// ---------- Loop ----------
void loop() {
  // LED: se aplica aquí y no dentro del callback BLE
  if (cambioLED) {
    cambioLED = false;
    analogWrite(LED_PIN, ledEncendido ? brillo : 0);
  }

  // Botón "altura a 0"
  if (pedirCero && sensorOK) {
    pedirCero = false;
    presionRef = bme.readPressure() / 100.0;
    alturaFiltrada = 0;
  }

  // Envío periódico de datos
  if (millis() - ultimoEnvio >= PERIODO_ENVIO_MS) {
    ultimoEnvio = millis();

    String msg;
    if (sensorOK) {
      float t = bme.readTemperature();
      float p = bme.readPressure() / 100.0;     // Pa -> hPa
      float a = bme.readAltitude(presionRef);   // metros respecto a la referencia
      float h = bme.readHumidity();             // % de humedad relativa
      alturaFiltrada = 0.8 * alturaFiltrada + 0.2 * a;  // suaviza el ruido

      msg = String(t, 2) + "," + String(p, 2) + "," + String(alturaFiltrada, 2) + "," + String(h, 1);
    } else {
      msg = "ERR";
    }

    Serial.println(msg);

    if (conectado) {
      dataChar->setValue((uint8_t*)msg.c_str(), msg.length());
      dataChar->notify();
    }
  }
}

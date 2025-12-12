#include <Arduino.h>
#include <NimBLEDevice.h>
#include "Constants.h"
#include "Types.h"
#include "Graficos.h"
#include "Control.h"
#include "GameLogic.h"
#include "Audio.h"

// ============================================
// VARIABLES GLOBALES BLE
// ============================================
NimBLEServer* pServer;
NimBLECharacteristic* pTxCharacteristic;
bool deviceConnected = false;

// ============================================
// INSTANCIAS DE CLASES
// ============================================
Graficos graficos;
Control control;
GameLogic gameLogic;
Audio audio(25);  // Buzzer en GPIO 25

// ============================================
// TIMERS
// ============================================
unsigned long lastUpdateTime = 0;
unsigned long lastRenderTime = 0;

// ============================================
// FUNCIONES BLE
// ============================================
void sendBLEFeedback(const char* message) {
  if (deviceConnected && pTxCharacteristic) {
    pTxCharacteristic->setValue(message);
    pTxCharacteristic->notify();
  }
}

class RxCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* pCharacteristic) override {
    std::string value = pCharacteristic->getValue();
    if (value.length() > 0) {
      String cmd = String(value.c_str());
      cmd.trim();

      // Procesar comando de inicio
      if (gameLogic.getEstado() == STATE_MENU || gameLogic.getEstado() == STATE_GAME_OVER) {
        gameLogic.reiniciar();
        sendBLEFeedback("STARTED");
        audio.playShoot();  // Sonido al iniciar
      } else {
        // Procesar comando en juego
        control.procesarComando(cmd);
      }
    }
  }
};

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer* pServer) override {
    deviceConnected = true;
    Serial.println("✅ MicroBlue CONECTADO");
    sendBLEFeedback("CONNECTED");
    audio.playPowerUp();  // Sonido de conexión
  }

  void onDisconnect(NimBLEServer* pServer) override {
    deviceConnected = false;
    Serial.println("❌ MicroBlue DESCONECTADO");
    control.resetMovement();
    NimBLEDevice::startAdvertising();
  }
};

// ============================================
// SETUP BLE
// ============================================
void setupBLE() {
  Serial.println("\n🚀 Iniciando BLE...");

  NimBLEDevice::init("ESP32_GameBLE");
  NimBLEDevice::setPower(ESP_PWR_LVL_P7);

  pServer = NimBLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  NimBLEService* pService = pServer->createService(SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_TX_UUID,
    NIMBLE_PROPERTY::NOTIFY
  );

  NimBLECharacteristic* pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_RX_UUID,
    NIMBLE_PROPERTY::WRITE
  );

  pRxCharacteristic->setCallbacks(new RxCallbacks());
  pService->start();

  NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("✅ BLE listo: ESP32_GameBLE");
}

// ============================================
// SETUP
// ============================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║ ODISEA DE ASTEROIDES v4.0                ║");
  Serial.println("║  TFT + BLE                               ║");
  Serial.println("╚══════════════════════════════════════════╝");

  // Inicializar audio (PRIMERO)
  Serial.println("\n🔊 Inicializando audio...");
  audio.init();
  Serial.println("✅ Audio OK");

  // Prueba de audio inmediata
  Serial.println("🔊 Prueba de audio...");
  audio.playShoot();
  delay(300);
  audio.playCollision();
  delay(300);

  // Inicializar pantalla TFT
  Serial.println("\n🖥️  Inicializando pantalla TFT...");
  graficos.init();
  Serial.println("✅ Pantalla TFT OK");

  // Inicializar juego
  Serial.println("\n🎮 Inicializando lógica del juego...");
  gameLogic.inicializar();
  Serial.println("✅ Juego inicializado");

  // Inicializar BLE
  setupBLE();

  Serial.println("\n🎮 Sistema listo!");
  Serial.println("   Pantalla TFT: 480x320 @ 50 FPS");
  Serial.println("   Control: MicroBlue (BLE)");
  Serial.println("   Audio: Buzzer GPIO 25");
  Serial.println("   Arquitectura: OOP con 4 clases");

  lastUpdateTime = millis();
  lastRenderTime = millis();

  // Mostrar menú inicial
  graficos.render(gameLogic);

  // Sonido de bienvenida
  audio.playPowerUp();
}

// ============================================
// LOOP
// ============================================
void loop() {
  unsigned long currentTime = millis();

  // ============================================
  // ⭐ ACTUALIZAR LÓGICA (cada 50ms = 20Hz)
  // ============================================
  if (currentTime - lastUpdateTime >= 50) {
    GameState estadoAnterior = gameLogic.getEstado();

    gameLogic.actualizar(control);

    // Detectar cambio a GAME_OVER
    if (estadoAnterior == STATE_RUNNING && gameLogic.getEstado() == STATE_GAME_OVER) {
      audio.playGameOver();  // Sonido de game over
    }

    control.resetShoot();  // Reset para disparo manual
    lastUpdateTime = currentTime;
  }

  // ============================================
  // ⭐ RENDERIZAR PANTALLA TFT (cada 20ms = 50 FPS)
  // ============================================
  if (currentTime - lastRenderTime >= 20) {
    graficos.render(gameLogic);
    lastRenderTime = currentTime;
  }

  delay(1);
}
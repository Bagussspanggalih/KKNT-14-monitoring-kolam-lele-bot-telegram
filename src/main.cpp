#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include "secrets.h"
#include "sensors.h"
#include "bot_logic.h"

// Inisialisasi Objek Network
WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// Timer untuk Long Polling (Bot)
int botRequestDelay = 1000; // Cek pesan tiap 1 detik
unsigned long lastTimeBotRan;

// ==========================================
// TASK 1: WORKER SENSOR (Berjalan di Core 1)
// ==========================================
// Tugas ini berjalan paralel, independen dari bot
void taskSensorCode(void * parameter) {
  for(;;) { 
    // Baca sensor dan update variabel global
    sharedPH = readRawPH();
    sharedTemp = readRawTemp();

    // Debugging (Opsional, bisa dihapus)
    // Serial.printf("[Core 1] Sensor Update: %.1f | %.1f\n", sharedPH, sharedTemp);

    // Wajib ada delay di FreeRTOS task agar tidak crash (Watchdog Timer)
    // Kita set 2 detik agar sensor stabil
    vTaskDelay(2000 / portTICK_PERIOD_MS); 
  }
}

// ==========================================
// SETUP SYSTEM
// ==========================================
void setup() {
  Serial.begin(115200);
  initSensors();

  // 1. Koneksi WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  // PENTING: Bypass SSL agar koneksi lancar di ESP32
  client.setInsecure();

  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung! IP: " + WiFi.localIP().toString());

  // 2. JALANKAN MULTITASKING (Task Sensor di Core 1)
  xTaskCreatePinnedToCore(
    taskSensorCode,   // Nama fungsi
    "SensorWorker",   // Nama task
    10000,            // Stack size
    NULL,             // Parameter
    1,                // Prioritas
    NULL,             // Handle task
    1                 // Core ID (0 atau 1)
  );

  Serial.println("Sistem Siap. Kirim /start di Telegram.");
}

// ==========================================
// MAIN LOOP: MANAGER BOT (Berjalan di Core 0)
// ==========================================
void loop() {
  // FITUR: AUTO RECONNECT
  // Jika WiFi putus, dia akan nyangkut disini sampai nyambung lagi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi Putus! Mencoba Reconnect...");
    WiFi.disconnect();
    WiFi.reconnect();
    delay(5000); 
    return;
  }

  // FITUR: TELEGRAM LONG POLLING
  if (millis() > lastTimeBotRan + botRequestDelay) {
    
    // Cek pesan baru
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages) {
      Serial.println("Pesan diterima!");
      handleNewMessages(numNewMessages, bot);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    
    lastTimeBotRan = millis();
  }
}
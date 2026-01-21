#include "sensors.h"

// Inisialisasi Variabel Global
volatile float sharedPH = 0.0;
volatile float sharedTemp = 0.0;

void initSensors() {
    // Jika nanti pakai sensor asli (DS18B20), inisialisasi di sini
    // sensors.begin();
    pinMode(34, INPUT); // Contoh pin analog pH
}

// Simulasi Data pH (Random 6.0 - 8.0)
float readRawPH() {
    // LOGIKA SIMULASI (Ganti dengan analogRead nanti)
    return random(60, 80) / 10.0; 
}

// Simulasi Data Suhu (Random 25.0 - 30.0)
float readRawTemp() {
    // LOGIKA SIMULASI (Ganti dengan library OneWire nanti)
    return random(250, 300) / 10.0;
}
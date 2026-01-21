#ifndef SENSORS_H
#define SENSORS_H
#include <Arduino.h>

// Variabel "Volatile" agar aman dibaca oleh 2 Core berbeda
extern volatile float sharedPH;
extern volatile float sharedTemp;

// Deklarasi Fungsi
void initSensors();
float readRawPH();
float readRawTemp();

#endif
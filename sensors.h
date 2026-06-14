#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// Asignación de pines de sensores
#define PIN_PIR 13
#define PIN_LDR 34        // Entrada analógica (ADC1_CH6)
#define PIN_TRIG 12
#define PIN_ECHO 14
#define PIN_DHT 27

// Umbrales de operación automatizada
const int UMBRAL_LUZ_BAJA = 1000;          // Calibración LDR en ESP32 (rango 0-4095)
const float UMBRAL_DISTANCIA_PUERTA = 20.0; // Distancia límite en centímetros

// Contenedor de estado de sensores
struct SensorData {
    float temperatura;
    float humedad;
    float distanciaUltra;
    int luzAmbiente;
    bool movimientoDetectado;
    bool activarLuzAutomatica; // Evaluación conjunta: PIR + LDR
};

// Interfaz pública del módulo
void initSensors();
void updateSensors(SensorData &data);

#endif
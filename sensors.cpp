#include "sensors.h"
#include <DHT.h> 

// Descomenta el que estés usando. Si es AZUL, usa DHT11. Si es BLANCO, usa DHT22.
#define DHTTYPE DHT11 
//#define DHTTYPE DHT22 

DHT dht(PIN_DHT, DHTTYPE);

void initSensors() {
    pinMode(PIN_PIR, INPUT);
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    dht.begin();
}

float readUltrasonic() {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    
    // Configura un tiempo de espera límite de 30ms para evitar bloqueos
    long duration = pulseIn(PIN_ECHO, HIGH, 30000); 
    if (duration == 0) return 999.0; 
    
    return (duration * 0.0343) / 2.0;
}

void updateSensors(SensorData &data) {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    
    if (!isnan(t)) data.temperatura = t;
    if (!isnan(h)) data.humedad = h;
    
    data.distanciaUltra = readUltrasonic();
    data.luzAmbiente = analogRead(PIN_LDR);
    data.movimientoDetectado = (digitalRead(PIN_PIR) == HIGH);

    // Lógica combinada: movimiento detectado Y nivel de luz por debajo del umbral establecido
    if (data.movimientoDetectado && (data.luzAmbiente < UMBRAL_LUZ_BAJA)) { 
        data.activarLuzAutomatica = true;
    } else {
        data.activarLuzAutomatica = false;
    }
}
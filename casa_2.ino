#include <WiFi.h>
#include <WebServer.h>
#include "sensors.h"
#include "actuators.h"
#include "servidor_web.h"

// Reemplaza con tus datos reales de WiFi
const char* ssid = "internet";
const char* password = "12345678";

#define PIN_POTENCIOMETRO 35 // Entrada analógica conectada al potenciómetro físico

SensorData currentData;
unsigned long ultimoMonitoreo = 0;
const unsigned long INTERVALO_SENSADO = 2000; // Cada 2 segundos lee temperatura y datos

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== Inicializando Nucleo Domotico ESP32 ===");
    
    // Inicializar hardware
    initSensors();
    initActuators();
    
    // Conectarse a la red local
    Serial.print("Estableciendo enlace con: ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    
    Serial.println("\n[Conexión establecida con éxito]");
    Serial.print("Dirección IP local asignada: http://");
    Serial.println(WiFi.localIP()); // Copia esta IP en tu navegador
    
    initWebServer();
}

void loop() {
    // Procesar solicitudes del cliente Web
    handleClientRequests();
    
    // 1. Monitoreo constante de datos cíclicos y automatizaciones
    if (millis() - ultimoMonitoreo >= INTERVALO_SENSADO) {
        updateSensors(currentData);
        ultimoMonitoreo = millis();
        
        // Automatización: Control de puerta por ultrasonido
        if (currentData.distanciaUltra < UMBRAL_DISTANCIA_PUERTA) {
            controlDoor(true); // Abre si detecta objeto a menos de 20cm
        } else {
            controlDoor(false); // Cierra si el objeto se aleja
        }
        
        // Automatización: Combinación PIR + LDR para el LED independiente 8
        setIndependentAutoLed(currentData.activarLuzAutomatica);
        
        // Reporte por puerto serie
        Serial.printf("[Telemetria] Temp: %.1fC | Hum: %.1f%% | Dist: %.1fcm | LDR: %d | LED8: %s\n",
                      currentData.temperatura, currentData.humedad, currentData.distanciaUltra,
                      currentData.luzAmbiente, currentData.activarLuzAutomatica ? "ON" : "OFF");
    }
    
    // 2. Control dinámico por Potenciómetro de forma asíncrona
    int lecturaPot = analogRead(PIN_POTENCIOMETRO);
    
    // El ESP32 tiene ADC de 12 bits (0-4095). Escalamos a 8 bits (0-255) para el PWM
    int intensidadMapeada = map(lecturaPot, 0, 4095, 0, 255);
    
    // Leer cuál LED seleccionó el usuario desde el Dashboard web
    int ledObjetivo = getSelectedLedForPot();
    
    // Aplicar la intensidad física actual al LED dinámico seleccionado
    setLedIntensity(ledObjetivo, intensidadMapeada);
    
    delay(20); 
}
#include "actuators.h"
#include <ESP32Servo.h>

Servo puertaServo;
bool estadosLeds[7] = {false, false, false, false, false, false, false};
int intensidadesLeds[7] = {128, 128, 128, 128, 128, 128, 128}; 

// NUEVO: Variable para recordar el estado y no saturar al motor
bool estadoPuertaAbierta = false; 

void initActuators() {
    // 1. SOLUCIÓN AL CONFLICTO DE TIMERS:
    // Reservamos los relojes internos exclusivamente para los servos
    // ANTES de iniciar los LEDs.
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);
    
    // Configuramos el servo
    puertaServo.setPeriodHertz(50);
    puertaServo.attach(PIN_SERVO_PUERTA, 500, 2400); 
    puertaServo.write(0); // Posición inicial
    estadoPuertaAbierta = false;
    
    // 2. Iniciamos los LEDs después de asegurar el servo
    for (int i = 0; i < 7; i++) {
        ledcAttach(PINES_LEDS[i], 5000, 8); 
        ledcWrite(PINES_LEDS[i], 0);        
    }
    
    pinMode(PIN_OCTAVO_LED_AUTO, OUTPUT);
    digitalWrite(PIN_OCTAVO_LED_AUTO, LOW);
}

void setLedState(int ledIndex, bool state) {
    if (ledIndex >= 0 && ledIndex < 7) {
        estadosLeds[ledIndex] = state;
        ledcWrite(PINES_LEDS[ledIndex], state ? intensidadesLeds[ledIndex] : 0);
    }
}

void setAllLedsState(bool state) {
    for (int i = 0; i < 7; i++) {
        estadosLeds[i] = state;
        ledcWrite(PINES_LEDS[i], state ? intensidadesLeds[i] : 0);
    }
}

void setLedIntensity(int ledIndex, int dutyCycle) {
    if (ledIndex >= 0 && ledIndex < 7) {
        intensidadesLeds[ledIndex] = dutyCycle;
        if (estadosLeds[ledIndex]) {
            ledcWrite(PINES_LEDS[ledIndex], dutyCycle);
        }
    }
}

void setIndependentAutoLed(bool state) {
    digitalWrite(PIN_OCTAVO_LED_AUTO, state ? HIGH : LOW);
}

void controlDoor(bool open) {
    // SOLUCIÓN A LA SATURACIÓN:
    // Solo le enviamos la señal al motor si realmente hay que mover la puerta
    if (open != estadoPuertaAbierta) {
        puertaServo.write(open ? 90 : 0); 
        estadoPuertaAbierta = open; // Actualizamos la memoria del estado
    }
}

bool getLedState(int ledIndex) {
    if (ledIndex >= 0 && ledIndex < 7) {
        return estadosLeds[ledIndex];
    }
    return false;
}
#ifndef ACTUATORS_H
#define ACTUATORS_H

#include <Arduino.h>

// Arreglos de control para los 7 LEDs principales
const uint8_t PINES_LEDS[7] = {15, 2, 4, 16, 17, 5, 18};

// Pin del octavo LED automatizado y servomotor de acceso
#define PIN_OCTAVO_LED_AUTO 19
#define PIN_SERVO_PUERTA 21

// Interfaz pública del módulo
void initActuators();
void setLedState(int ledIndex, bool state);
void setAllLedsState(bool state);
void setLedIntensity(int ledIndex, int dutyCycle); 
void setIndependentAutoLed(bool state);
void controlDoor(bool open);
bool getLedState(int ledIndex);

#endif
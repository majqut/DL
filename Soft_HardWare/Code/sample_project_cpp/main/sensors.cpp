#include "sensors.h"
#include <Arduino.h>

// Twoje piny:
#define PUMP_PIN    15
#define BATTERY_PIN 34

// Prywatna funkcja pomocnicza do uśredniania próbek
static int odczytaj_srednia(int pin, int probki = 50) {
    long suma = 0;
    for(int i = 0; i < probki; i++) {
        suma += analogRead(pin);
        delay(2);
    }
    return suma / probki;
}

void sensors_init() {
    pinMode(PUMP_PIN, OUTPUT);
    digitalWrite(PUMP_PIN, 0); // Pompka na start wyłączona
}

float get_battery_voltage() {
    int raw = odczytaj_srednia(BATTERY_PIN);
    float napiecieNaPinie = (raw / 4095.0f) * 3.3f;
    return napiecieNaPinie * 2.0f; // Mnożnik x2 dla dzielnika
}

void trigger_pump(int duration_ms) {
    printf("[SPRZĘT] Uruchamiam pompkę na %d ms...\n", duration_ms);
    digitalWrite(PUMP_PIN, 1);
    delay(duration_ms);
    digitalWrite(PUMP_PIN, 0);
    printf("[SPRZĘT] Pompka wyłączona.\n");
}
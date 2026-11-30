#pragma once

// Inicjalizacja pinów sprzętowych
void sensors_init();

// Pobór i przeliczenie napięcia baterii (pin 34)
float get_battery_voltage();

// Fizyczne uruchomienie pompki na określony czas (pin 15)
void trigger_pump(int duration_ms = 3000);
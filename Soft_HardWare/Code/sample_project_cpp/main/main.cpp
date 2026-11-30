#include <cstdio>
#include <Arduino.h>
#include "sensors.h"      // Moduł 1: Pobór danych
#include "network_mqtt.h" // Moduł 2: Wysyłka danych

// Twoje dane sieci Wi-Fi:
const char* WIFI_SSID = "NETIASPOT-H2rM";
const char* WIFI_PASS = "pCZk6DAq4VxK";

extern "C" void app_main(void)
{
    initArduino();

    // 1. Inicjalizacja modułów
    sensors_init();
    network_init(WIFI_SSID, WIFI_PASS);

    printf("=== SYSTEM URUCHOMIONY POPRAWNIE ===\n");

    unsigned long ostatniPomiar = 0;

    while(1) {
        // Obsługa nasłuchu MQTT w tle (odbieranie kliknięć "Podlej" ze strony)
        network_loop();

        // Pobór i wysyłka danych co 3 sekundy:
        if (millis() - ostatniPomiar >= 30000) {
            ostatniPomiar = millis();

            // 1. POBÓR DANYCH (z pliku sensors.cpp)
            float bateria = get_battery_voltage();
            printf("Pomiar lokalny -> Bateria: %.2f V\n", bateria);

            // 2. WYSYŁKA NA STRONĘ (z pliku network_mqtt.cpp)
            send_telemetry_to_web(bateria);
        }

        delay(10); // Krótki odpoczynek dla procesora
    }
}
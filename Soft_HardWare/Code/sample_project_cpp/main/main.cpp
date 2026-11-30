#include <cstdio>
#include <Arduino.h>
#include <WiFi.h>
#include "esp_sleep.h"
#include "sensors.h"
#include "network_mqtt.h"

//static const char* WIFI_SSID = "NETIASPOT-H2rM";
static const char* WIFI_SSID = "iPhone";
static const char* WIFI_PASS = "1234567890";
//static const char* WIFI_PASS = "pCZk6DAq4VxK";

// 10 minut w milisekundach
static constexpr unsigned long PERIODIC_MEASURE_MS = 10UL * 60UL * 1000UL;
// Krok light sleep: kompromis między oszczędnością energii a reakcją na komendy MQTT
static constexpr uint64_t LIGHT_SLEEP_STEP_US = 250ULL * 1000ULL;

extern "C" void app_main(void) {
    initArduino();
    sensors_init();
    network_init(WIFI_SSID, WIFI_PASS);

    printf("=== TRYB: POMIAR CO 10 MIN + KOMENDY ZE STRONY (LIGHT SLEEP) ===\n");

    // Pierwszy pomiar na starcie, a kolejne co 10 minut
    unsigned long last_measure_ms = millis() - PERIODIC_MEASURE_MS;

    while (true) {
        network_loop();

        unsigned long now = millis();
        if (now - last_measure_ms >= PERIODIC_MEASURE_MS) {
            last_measure_ms = now;
            float bateria = get_battery_voltage();
            printf("[AUTO 10m] Bateria: %.2f V\n", bateria);
            send_telemetry_to_web(bateria);
        }

        //esp_sleep_enable_timer_wakeup(LIGHT_SLEEP_STEP_US);
        //esp_light_sleep_start();
        delay(10);
    }
}
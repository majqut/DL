#include "network_mqtt.h"
#include "sensors.h"
#include <WiFi.h>
#include "esp_wifi.h"
#include <cstdio>
#include <cstring>
#include "mqtt_client.h"

static const char* topic_telemetry = "eit/plant_guard_426871_9f2a/telemetry";
static const char* topic_command   = "eit/plant_guard_426871_9f2a/command";

static esp_mqtt_client_handle_t mqtt_client = NULL;

static bool equals_payload(const esp_mqtt_event_t* event, const char* cmd) {
    if (event == nullptr || event->data == nullptr || cmd == nullptr) {
        return false;
    }
    size_t len = strlen(cmd);
    return event->data_len == static_cast<int>(len) &&
           strncmp(event->data, cmd, len) == 0;
}

static void mqtt_event_handler(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data) {
    (void)handler_args;
    (void)base;
    esp_mqtt_event_handle_t event = static_cast<esp_mqtt_event_handle_t>(event_data);

    switch (static_cast<esp_mqtt_event_id_t>(event_id)) {
        case MQTT_EVENT_CONNECTED:
            printf("[MQTT] Polaczono z brokerem emqx.io!\n");
            esp_mqtt_client_subscribe(mqtt_client, topic_command, 0);
            break;

        case MQTT_EVENT_DATA:
            printf("[MQTT] Odebrano wiadomosc: %.*s\n", event->topic_len, event->topic);
            if (equals_payload(event, "PUMP_ON")) {
                trigger_pump(3000);
            } else if (equals_payload(event, "GET_DATA")) {
                printf("[MQTT] Wymuszone odswiezenie na zadanie strony!\n");
                send_telemetry_to_web(get_battery_voltage());
            }
            break;

        case MQTT_EVENT_DISCONNECTED:
            printf("[MQTT] Rozlaczono z brokerem.\n");
            break;

        default:
            break;
    }
}

void network_init(const char* ssid, const char* password) {
    printf("[WiFi] Laczenie z: %s\n", ssid);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        printf(".");
    }
    printf("\n[WiFi] Polaczono! IP: %s\n", WiFi.localIP().toString().c_str());

    // Wylaczenie oszczedzania energii modemu Wi-Fi na czas testu
    WiFi.setSleep(true);
    esp_wifi_set_ps(WIFI_PS_MIN_MODEM);

    esp_mqtt_client_config_t mqtt_cfg = {};
    mqtt_cfg.broker.address.uri = "mqtt://broker.emqx.io:1883";

    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(mqtt_client, static_cast<esp_mqtt_event_id_t>(ESP_EVENT_ANY_ID), mqtt_event_handler, NULL);
    esp_mqtt_client_start(mqtt_client);
}

void network_loop() {
}

void send_telemetry_to_web(float battery_voltage) {
    if (mqtt_client == NULL) {
        return;
    }

    char payload[64];
    snprintf(payload, sizeof(payload), "{\"batt\": %.2f}", battery_voltage);

    esp_mqtt_client_publish(mqtt_client, topic_telemetry, payload, 0, 0, 1);
    printf("[MQTT] Wyslano na strone: %s\n", payload);
}
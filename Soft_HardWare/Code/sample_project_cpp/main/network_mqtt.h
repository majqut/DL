#pragma once

// Inicjalizacja połączenia Wi-Fi oraz brokera MQTT
void network_init(const char* ssid, const char* password);

// Utrzymanie połączenia i nasłuch rozkazów ze strony (wywoływane w pętli)
void network_loop();

// Wysłanie paczki danych telemetrycznych na stronę
void send_telemetry_to_web(float battery_voltage);
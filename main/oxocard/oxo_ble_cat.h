/* Funkpetze: Gerätekategorie aus den BLE-Werbedaten (Tracker, Sensor, Beacon) */
#pragma once
#include <stdint.h>

/* Nach Rang geordnet: eine höhere Kategorie ersetzt eine niedrigere, nie umgekehrt */
enum { BLE_CAT_NONE, BLE_CAT_BEACON, BLE_CAT_SENSOR, BLE_CAT_TRACKER };

/* Rohdaten einer Werbung oder Scan-Antwort (AD-Elemente), ohne NimBLE, damit am PC testbar */
uint8_t ble_category(const uint8_t *data, uint8_t len);

/* Funkpetze: Gerätekategorie aus den BLE-Werbedaten (Tracker, Sensor, Beacon) */
#pragma once
#include <stdint.h>

/* Nach Rang geordnet: eine höhere Kategorie ersetzt eine niedrigere, nie umgekehrt */
enum { BLE_CAT_NONE, BLE_CAT_BEACON, BLE_CAT_SENSOR, BLE_CAT_TRACKER };

/* Rohdaten einer Werbung oder Scan-Antwort (AD-Elemente), ohne NimBLE, damit am PC testbar */
uint8_t ble_category(const uint8_t *data, uint8_t len);

/* Kurzname zur Bluetooth-Firmenkennung (Bluetooth SIG, siehe ble_company.h), NULL = unbekannt.
 * Das ist die Firma, die das Datenformat angemeldet hat, oft der Chip- statt der Gerätehersteller. */
const char *ble_company_name(uint16_t id);

/* Funkpetze: BLE-Scan über den normalen Bluetooth-Empfänger des ESP32 (NimBLE, nur Beobachter) */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "oxo_ble_cat.h"

typedef struct {
    uint8_t addr[6];
    int8_t rssi;      /* geglättet, dBm */
    int8_t rssi_max;
    int16_t rssi_q;   /* geglättet, 1/4 dBm (intern) */
    uint32_t pkts;    /* empfangene Meldungen */
    uint8_t alarm;    /* 0 = unauffällig, 1 = Tracker (Zustand unbekannt), 2 = Tracker vom Besitzer getrennt */
    bool named;       /* Bezeichnung ist ein echter Gerätename */
    uint8_t cat;      /* BLE_CAT_..., siehe oxo_ble_cat.h; belegt Füllbytes */
    uint32_t seen_ms;
    uint32_t since_ms; /* ohne Unterbrechung empfangen seit (0 = noch nicht wieder gehört) */
    char label[18];
} ble_dev_t;

bool ble_scan_start(void);                 /* beim ersten Aufruf: Bluetooth starten */
void ble_scan_stop(void);
void ble_shutdown(void); /* Bluetooth ganz aus, beim Verlassen der Bluetooth-Seite */
int ble_snapshot(ble_dev_t *out, int max); /* nach Signalstärke sortiert, nur die letzten 30 s */
bool ble_get(const uint8_t addr[6], ble_dev_t *out); /* ein Gerät nach Adresse, fürs Peilen */
uint32_t ble_now_ms(void);
uint32_t ble_scan_responses(void); /* Antworten auf Scan-Anfragen, zur Kontrolle */
const char *ble_status(void);              /* NULL = alles gut, sonst Fehlertext */

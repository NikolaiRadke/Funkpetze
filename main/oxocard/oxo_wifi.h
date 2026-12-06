#pragma once
/* WLAN-Liste: Netze in der Nähe per passivem Scan (die Petze sendet dabei nichts) */
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t bssid[6];
    char ssid[33];   /* leer = verborgenes Netz */
    uint8_t channel; /* 1-13 */
    int8_t rssi;     /* geglättet, dBm (Liste) */
    int8_t rssi_raw; /* letzter Messwert, dBm (Peilen) */
    uint32_t hits;   /* wie oft gehört; ändert sich bei jedem neuen Messwert */
    int64_t seen_us; /* zuletzt gehört */
} wifi_net_t;

void wifi_list_begin(void); /* Funkteil vorher mit oxo_radio_release freigeben */
void wifi_list_end(void);   /* danach oxo_radio_after_bt für den SDR-Empfang */
void wifi_list_poll(void);  /* regelmäßig aufrufen: übernimmt fertige Scans, startet den nächsten */
int wifi_snapshot(wifi_net_t *out, int max); /* nach Signalstärke sortiert */
bool wifi_get(const uint8_t bssid[6], wifi_net_t *out);
/* Peilen: nur noch diesen Kanal scannen (0 = alle). Ein Kanal allein liefert etwa sechs
 * Messwerte pro Sekunde statt einem alle 1,6 s. */
void wifi_list_focus(uint8_t channel);

/* Spektrum: Zeitpunkt des letzten vollständigen Durchlaufs über alle Kanäle (0 = nie) und
 * das stärkste Netz auf einem Kanal, gehört innerhalb max_age_us. Rückgabe: Anzahl Netze. */
int64_t wifi_last_full_us(void);
int wifi_channel_info(int channel, int64_t max_age_us, wifi_net_t *best);

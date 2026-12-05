/* Schnittstelle zwischen Oxocard-Oberfläche und dem ESP-SDR-Empfänger (receiver.c). */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

/* Funkteil gehört entweder dem PC (serielles Protokoll) oder der Oberfläche. */
extern SemaphoreHandle_t oxo_radio_lock;
/* Zeitpunkt des letzten Befehls vom PC (esp_timer, µs). */
extern volatile int64_t oxo_host_seen_us;

/* Alle Aufrufe nur mit gehaltenem oxo_radio_lock. */
void oxo_radio_tune(unsigned mhz);
void oxo_radio_gain(unsigned code);
unsigned oxo_radio_gain_max(void);
void oxo_radio_agc(void); /* Verstärkung wieder automatisch (für Bluetooth) */
void oxo_radio_release(void); /* Funkteil im Werkszustand an Bluetooth übergeben */
void oxo_radio_after_bt(void); /* nach Bluetooth: WLAN-Treiber neu, Funkteil frisch für das SDR */
/* rate: 0 = 80 MS/s, 1 = 40 MS/s, 6 = 16 MS/s. Liefert IQ10-Wörter
 * (I in Bit 0..9, Q in Bit 10..19, Verstärkung ab Bit 20). */
bool oxo_radio_capture(unsigned n, unsigned rate, const uint32_t **words);
/* Entwicklerseite: µs je Schritt eines Mitschnitts (Prüfen, Füllen, Filter, Vorbereiten,
 * Mitschnitt, Aufräumen, Kontrolle) */
#define OXO_CAP_STEPS 7
extern float oxo_cap_us[OXO_CAP_STEPS];
void oxo_radio_defaults(void);
/* Analogfilter: BBTOP-Code 0..127 (klein = breit), -1 = PHY-Vorgabe */
void oxo_radio_filter(int code);

void oxo_ui_start(void);
/* Befehle der Oberfläche über die serielle Schnittstelle (Messskript). false = nicht zuständig. */
bool oxo_ui_command(const char *line);
void oxo_reply(const char *text, int length);

/* Funkpetze: WLAN-Hersteller aus der MAC-Adresse (IEEE-OUI), ohne ESP-IDF, damit am PC testbar */
#pragma once
#include <stdint.h>

/* Kurzname des Herstellers, NULL = unbekannt oder lokal vergebene (zufällige) Adresse */
const char *oui_vendor(const uint8_t mac[6]);

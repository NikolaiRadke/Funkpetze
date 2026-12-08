/* Funkpetze: WLAN-Hersteller aus der MAC-Adresse. Die Tabelle (oxo_oui_data.h, ~870 KB im Flash)
 * erzeugt tools/mkoui.py aus den IEEE-Listen. Erst der längste Präfix (MA-S 36 Bit, MA-M 28 Bit),
 * dann MA-L (24 Bit). Lokal vergebene Adressen (Bit 1 im ersten Byte) haben keinen Hersteller:
 * Router für Gast- und Zusatznetze, Handy-Hotspots mit Zufallsadresse. */
#include "oxo_oui.h"
#include <stddef.h>
#include "oxo_oui_data.h"

#define FIND(keys, names, count, v)                                   \
    do {                                                              \
        int lo = 0, hi = (count) - 1;                                 \
        while (lo <= hi) {                                            \
            int m = (lo + hi) / 2;                                    \
            if ((keys)[m] == (v)) return oui_names + oui_name_off[(names)[m]]; \
            if ((keys)[m] < (v)) lo = m + 1;                          \
            else hi = m - 1;                                          \
        }                                                             \
    } while (0)

const char *oui_vendor(const uint8_t a[6]) {
    if (a[0] & 0x02) return NULL;
    uint64_t v36 = (uint64_t)a[0] << 28 | (uint64_t)a[1] << 20 | (uint64_t)a[2] << 12 | (uint64_t)a[3] << 4 | a[4] >> 4;
    uint32_t v28 = (uint32_t)a[0] << 20 | (uint32_t)a[1] << 12 | (uint32_t)a[2] << 4 | a[3] >> 4;
    uint32_t v24 = (uint32_t)a[0] << 16 | (uint32_t)a[1] << 8 | a[2];
    FIND(oui36_key, oui36_name, OUI36_COUNT, v36);
    FIND(oui28_key, oui28_name, OUI28_COUNT, v28);
    FIND(oui24_key, oui24_name, OUI24_COUNT, v24);
    return NULL;
}

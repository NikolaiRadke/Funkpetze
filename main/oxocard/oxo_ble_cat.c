/* Funkpetze: Gerätekategorie aus den BLE-Werbedaten
 *
 * Nur Merkmale, die eindeutig festgelegt sind; alles andere bleibt BLE_CAT_NONE ("unbekannt").
 * 16-Bit-UUIDs laut Bluetooth SIG (Member UUIDs), Trackertypen nach AirGuard (seemoo-lab,
 * Apache-2.0), BTHome-Kopfbyte nach bthome-ble (MIT). Kein Code übernommen, nur die Formate.
 *
 * Die Rohdaten werden selbst durchlaufen: NimBLE (ble_hs_adv_parse_fields) behält von
 * mehreren Service-Data-Elementen nur das letzte. */
#include "oxo_ble_cat.h"

#define AD_UUID16_SOME 0x02 /* unvollständige Liste 16-Bit-Dienste */
#define AD_UUID16_ALL  0x03 /* vollständige Liste 16-Bit-Dienste */
#define AD_SVC_DATA16  0x16 /* Dienstdaten mit 16-Bit-UUID */
#define AD_MFG_DATA    0xFF /* Herstellerdaten */

static uint8_t tracker_uuid(uint16_t u) {
    switch (u) {
    case 0xFEED: /* Tile */
    case 0xFD84: /* Tile */
    case 0xFD5A: /* Samsung SmartTag */
    case 0xFE33: /* Chipolo */
        return BLE_CAT_TRACKER;
    }
    return BLE_CAT_NONE;
}

static uint8_t svc_data(uint16_t u, const uint8_t *p, uint8_t n) {
    uint8_t c = tracker_uuid(u);
    if (c) return c;
    if (u == 0xFEAA && n >= 1) { /* Google: Rahmentyp im ersten Byte */
        if (p[0] == 0x40 || p[0] == 0x41) return BLE_CAT_TRACKER; /* Find My Device Network */
        if (p[0] == 0x00 || p[0] == 0x10 || p[0] == 0x20 || p[0] == 0x30)
            return BLE_CAT_BEACON; /* Eddystone UID, URL, TLM, EID */
    }
    if (u == 0xFCD2 && n >= 1 && ((p[0] >> 5) & 7) == 2) return BLE_CAT_SENSOR; /* BTHome v2 */
    return BLE_CAT_NONE;
}

static uint8_t mfg_data(const uint8_t *p, uint8_t n) {
    if (n < 4 || (p[0] | p[1] << 8) != 0x004C) return BLE_CAT_NONE; /* nur Apple */
    if (p[2] == 0x02 && p[3] == 0x15 && n >= 25) return BLE_CAT_BEACON; /* iBeacon */
    /* Find My (Typ 0x12): Bits 4-5 des Statusbytes = Geräteart. 1 AirTag, 2 Find-My-Zubehör.
     * 0 (iPhone, Mac) und 3 (AirPods) sind keine Tracker. */
    if (p[2] == 0x12 && n >= 5) {
        uint8_t cls = (p[4] >> 4) & 3;
        if (cls == 1 || cls == 2) return BLE_CAT_TRACKER;
    }
    return BLE_CAT_NONE;
}

uint8_t ble_category(const uint8_t *data, uint8_t len) {
    uint8_t best = BLE_CAT_NONE;
    for (uint8_t i = 0; i + 1 < len;) {
        uint8_t n = data[i]; /* Länge inkl. Typbyte */
        if (n == 0 || i + 1 + n > len) break;
        uint8_t type = data[i + 1], c = BLE_CAT_NONE;
        const uint8_t *p = &data[i + 2];
        uint8_t pn = n - 1;
        if (type == AD_UUID16_SOME || type == AD_UUID16_ALL) {
            for (uint8_t k = 0; k + 1 < pn; k += 2) {
                uint8_t t = tracker_uuid(p[k] | p[k + 1] << 8);
                if (t > c) c = t;
            }
        } else if (type == AD_SVC_DATA16 && pn >= 2)
            c = svc_data(p[0] | p[1] << 8, p + 2, pn - 2);
        else if (type == AD_MFG_DATA)
            c = mfg_data(p, pn);
        if (c > best) best = c;
        i += 1 + n;
    }
    return best;
}

#include <stddef.h>
#include "ble_company.h"

const char *ble_company_name(uint16_t id) {
    int lo = 0, hi = BLE_CO_COUNT - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (ble_co_id[m] == id) return ble_co_names + ble_co_off[m];
        if (ble_co_id[m] < id) lo = m + 1;
        else hi = m - 1;
    }
    return NULL;
}

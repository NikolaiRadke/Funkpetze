/* Funkpetze: BLE-Scan (Machbarkeitstest)
 *
 * Nutzt den eingebauten Bluetooth-Empfänger des ESP32. Aktiver Scan (ab 3.0): Die Petze
 * schickt kurze Scan-Anfragen mit zufälliger Adresse, damit Geräte ihren Namen nennen. Erkennt Geräte an Name, Hersteller-ID und
 * Dienst-UUIDs; bekannte Tracker werden markiert. Die Kategorie (Tracker, Sensor, Beacon)
 * bestimmt oxo_ble_cat.c. */
#include "oxo_ble.h"
#include "oxo_text.h"
#include <stdio.h>
#include <string.h>
#include "esp_bt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

#define MAX_DEV 40
static ble_dev_t devs[MAX_DEV];
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
static volatile bool inited, synced, want_scan, scanning;
static const char *status;
static uint8_t own_addr = BLE_OWN_ADDR_PUBLIC;
static volatile uint32_t scan_rsp;

static uint32_t now_ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }
uint32_t ble_now_ms(void) { return now_ms(); }

/* Bezeichnung aus den Werbedaten. Rückgabe: Alarmstufe (siehe ble_dev_t.alarm).
 *
 * Apple Find My (Hersteller 0x004C, Typ 0x12): Die kurze Form (Länge 0x02) sendet ein
 * Gerät in der Nähe seines Besitzers, die lange Form (Länge 0x19, voller Schlüssel) erst,
 * wenn es etwa 15 Minuten vom Besitzer getrennt ist. Bits 4-5 des Statusbytes nennen die
 * Geräteart: 0 Apple-Gerät (iPhone, Mac), 1 AirTag, 2 Find-My-Zubehör, 3 AirPods.
 * Google Find Hub (Dienst 0xFEAA): Rahmen 0x41 = Schutzmodus aktiv, also getrennt.
 * Tile und Samsung SmartTag: Zustand nicht erkennbar, deshalb nur Stufe 1. */
static uint8_t classify(const struct ble_hs_adv_fields *f, char *label, size_t n, bool *is_name) {
    uint8_t alarm = 0;
    label[0] = 0;
    *is_name = false;
    for (int i = 0; i < f->num_uuids16; i++) {
        uint16_t u = f->uuids16[i].value;
        if (u == 0xFEED || u == 0xFD84) { snprintf(label, n, "Tile"); alarm = 1; }
        if (u == 0xFD5A) { snprintf(label, n, "SmartTag"); alarm = 1; }
    }
    if (f->svc_data_uuid16 && f->svc_data_uuid16_len >= 3) {
        uint16_t u = f->svc_data_uuid16[0] | f->svc_data_uuid16[1] << 8;
        uint8_t frame = f->svc_data_uuid16[2];
        if (u == 0xFEED || u == 0xFD84) { snprintf(label, n, "Tile"); alarm = 1; }
        if (u == 0xFD5A) { snprintf(label, n, "SmartTag"); alarm = 1; }
        if (u == 0xFEAA && frame == 0x41) { snprintf(label, n, "Google-Tag"); alarm = 2; }
        if (u == 0xFEAA && frame == 0x40) snprintf(label, n, "Google-Tag");
        if (u == 0xFE2C && !label[0]) snprintf(label, n, "Google");
    }
    if (alarm) return alarm;
    if (f->mfg_data && f->mfg_data_len >= 2) {
        uint16_t c = f->mfg_data[0] | f->mfg_data[1] << 8;
        uint8_t t = f->mfg_data_len >= 3 ? f->mfg_data[2] : 0;
        if (c == 0x004C && t == 0x12 && f->mfg_data_len >= 5) {
            const char *kind[4] = {TR(S_BLE_APPLE), "AirTag", "FindMy-Tag", "AirPods"};
            uint8_t len = f->mfg_data[3], cls = (f->mfg_data[4] >> 4) & 3;
            bool separated = len >= 0x19;
            snprintf(label, n, "%s", kind[cls]);
            /* Getrennte AirTags und Find-My-Anhänger sind der Stalking-Fall */
            if (separated && (cls == 1 || cls == 2)) return 2;
            return 0;
        }
        if (c == 0x004C) snprintf(label, n, "Apple");
        else
            switch (c) {
            case 0x0075: snprintf(label, n, "Samsung"); break;
            case 0x0006: snprintf(label, n, "Microsoft"); break;
            case 0x00E0: snprintf(label, n, "Google"); break;
            case 0x0157: snprintf(label, n, "Huami"); break;
            case 0x038F: snprintf(label, n, "Xiaomi"); break;
            default: snprintf(label, n, TR(S_BLE_COMPANY), c); break;
            }
    }
    if (f->name && f->name_len) { /* Name hat Vorrang vor Herstellerangabe */
        size_t k = f->name_len < n - 1 ? f->name_len : n - 1;
        for (size_t i = 0; i < k; i++) label[i] = (f->name[i] >= 32 && f->name[i] < 127) ? f->name[i] : '?';
        label[k] = 0;
        *is_name = true;
    }
    return 0;
}

static int gap_event(struct ble_gap_event *ev, void *arg) {
    if (ev->type == BLE_GAP_EVENT_DISC_COMPLETE) {
        scanning = false;
        return 0;
    }
    if (ev->type != BLE_GAP_EVENT_DISC) return 0;
    if (ev->disc.event_type == BLE_HCI_ADV_RPT_EVTYPE_SCAN_RSP) scan_rsp++;
    struct ble_hs_adv_fields f;
    char label[18];
    uint8_t alarm = 0;
    bool is_name = false;
    if (ble_hs_adv_parse_fields(&f, ev->disc.data, ev->disc.length_data) == 0)
        alarm = classify(&f, label, sizeof(label), &is_name);
    else
        label[0] = 0;
    int8_t rssi = ev->disc.rssi;
    uint32_t t = now_ms();
    taskENTER_CRITICAL(&mux);
    int slot = -1, oldest = 0;
    for (int i = 0; i < MAX_DEV; i++) {
        if (devs[i].seen_ms && !memcmp(devs[i].addr, ev->disc.addr.val, 6)) { slot = i; break; }
        if (devs[i].seen_ms < devs[oldest].seen_ms) oldest = i;
    }
    if (slot < 0) {
        slot = oldest;
        memset(&devs[slot], 0, sizeof(devs[slot]));
        memcpy(devs[slot].addr, ev->disc.addr.val, 6);
        devs[slot].rssi = devs[slot].rssi_max = rssi;
        devs[slot].rssi_q = rssi * 4;
    } else { /* halb alt, halb neu: schnell genug fürs Peilen (AirTag: alle 2 s). In 1/4 dBm
              * gerechnet, sonst bleibt der Wert wegen Ganzzahl-Rundung an 1 dB hängen. */
        devs[slot].rssi_q = (int16_t)((devs[slot].rssi_q + rssi * 4) / 2);
        devs[slot].rssi = (int8_t)((devs[slot].rssi_q - 2) / 4);
    }
    devs[slot].pkts++;
    if (rssi > devs[slot].rssi_max) devs[slot].rssi_max = rssi;
    /* Bezeichnung nur durch gleich- oder höherrangige ersetzen (Scan-Antworten ohne
     * Find-My-Daten sollen ein erkanntes AirTag nicht überschreiben) */
    /* Ein Gerätename (kommt meist erst in der Scan-Antwort) hat Vorrang vor der Hersteller-
     * angabe aus der normalen Werbung, ein erkannter Tracker vor beidem. */
    bool better = alarm > devs[slot].alarm || (alarm == devs[slot].alarm && (is_name || !devs[slot].named));
    if (label[0] && better) {
        snprintf(devs[slot].label, sizeof(devs[slot].label), "%s", label);
        devs[slot].named = is_name;
    }
    if (alarm > devs[slot].alarm) devs[slot].alarm = alarm;
    uint8_t cat = ble_category(ev->disc.data, ev->disc.length_data);
    if (cat > devs[slot].cat) devs[slot].cat = cat; /* Scan-Antworten ohne Merkmal löschen nichts */
    /* „Seit“ zählt nur, solange die Petze ununterbrochen zuhört und das Gerät nicht länger als
     * 30 s schweigt (so lange bleibt es auch in der Liste); sonst beginnt es neu. */
    if (!devs[slot].since_ms || t - devs[slot].seen_ms > 30000) devs[slot].since_ms = t ? t : 1;
    devs[slot].seen_ms = t ? t : 1;
    taskEXIT_CRITICAL(&mux);
    return 0;
}

static void start_disc(void) {
    struct ble_gap_disc_params p = {0};
    p.passive = 0;           /* aktiv: kurz nachfragen, dann nennen viele Geräte ihren Namen */
    p.filter_duplicates = 0; /* jede Meldung, damit die Signalstärke aktuell bleibt */
    p.itvl = 0x50;           /* 50 ms */
    p.window = 0x50;         /* durchgehend */
    if (ble_gap_disc(own_addr, BLE_HS_FOREVER, &p, gap_event, NULL) == 0) scanning = true;
    else status = TR(S_BLE_NOSCAN);
}

static void on_sync(void) {
    /* Für die Anfragen eine zufällige Adresse statt der festen Chip-Adresse */
    ble_addr_t a;
    if (ble_hs_id_gen_rnd(1, &a) == 0 && ble_hs_id_set_rnd(a.val) == 0) own_addr = BLE_OWN_ADDR_RANDOM;
    synced = true;
    if (want_scan) start_disc();
}

static void host_task(void *param) {
    nimble_port_run();
    nimble_port_freertos_deinit();
}

bool ble_scan_start(void) {
    want_scan = true;
    if (!inited) {
        inited = true;
        esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT); /* nur BLE: Speicher von Classic freigeben */
        if (nimble_port_init() != ESP_OK) {
            status = TR(S_BLE_NOBT);
            return false;
        }
        ble_hs_cfg.sync_cb = on_sync;
        nimble_port_freertos_init(host_task);
        return true;
    }
    if (synced && !scanning) start_disc();
    return status == NULL;
}

/* Bluetooth ganz abschalten (Host und Controller), beim Verlassen der Bluetooth-Seite.
 * Beim nächsten Besuch startet ble_scan_start es neu. */
void ble_shutdown(void) {
    if (!inited) return;
    ble_scan_stop();
    if (nimble_port_stop() == 0) nimble_port_deinit(); /* gibt auch den Controller frei */
    taskENTER_CRITICAL(&mux); /* nicht zugehört: „seit“ beginnt beim nächsten Empfang neu */
    for (int i = 0; i < MAX_DEV; i++) devs[i].since_ms = 0;
    taskEXIT_CRITICAL(&mux);
    inited = synced = scanning = false;
    status = NULL;
}

void ble_scan_stop(void) {
    want_scan = false;
    if (synced && scanning) {
        ble_gap_disc_cancel();
        scanning = false;
    }
}

int ble_snapshot(ble_dev_t *out, int max) {
    uint32_t t = now_ms();
    int n = 0;
    taskENTER_CRITICAL(&mux);
    for (int i = 0; i < MAX_DEV && n < max; i++)
        if (devs[i].seen_ms && t - devs[i].seen_ms < 30000) out[n++] = devs[i];
    taskEXIT_CRITICAL(&mux);
    /* Aktive Geräte vor verstummten (5 s), dann höchste Alarmstufe, dann Signalstärke */
    for (int i = 1; i < n; i++)
        for (int j = i; j > 0; j--) {
            ble_dev_t *a = &out[j - 1], *b = &out[j];
            bool fa = t - a->seen_ms <= 5000, fb = t - b->seen_ms <= 5000;
            bool swap = (fb && !fa) ||
                        (fb == fa && (b->alarm > a->alarm || (b->alarm == a->alarm && b->rssi > a->rssi)));
            if (!swap) break;
            ble_dev_t tmp = *a;
            *a = *b;
            *b = tmp;
        }
    return n;
}

bool ble_get(const uint8_t addr[6], ble_dev_t *out) {
    bool found = false;
    taskENTER_CRITICAL(&mux);
    for (int i = 0; i < MAX_DEV; i++)
        if (devs[i].seen_ms && !memcmp(devs[i].addr, addr, 6)) {
            *out = devs[i];
            found = true;
            break;
        }
    taskEXIT_CRITICAL(&mux);
    return found;
}

uint32_t ble_scan_responses(void) { return scan_rsp; }

const char *ble_status(void) {
    /* Nur Fehler; während des Starts zeigt die Seite „Suche läuft“, solange die Liste leer ist */
    return status;
}

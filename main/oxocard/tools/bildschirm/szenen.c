/* Funkpetze: Szenen für die Bildschirmfotos im README.
 * Bindet oxo_ui.c direkt ein, damit die Szenen den Zustand der Oberfläche setzen können.
 * Aufruf: szenen SPRACHE ZIELORDNER [NAME ...]  (Sprache 0 = de, 1 = en, ...) */
#include "shim.h"
#include "oxo_ui.c"

extern const char *sim_out;
extern ble_dev_t sim_ble[40];
extern int sim_ble_n;
extern uint32_t sim_now_ms;
extern wifi_net_t sim_wifi[32];
extern int sim_wifi_n;
extern int64_t sim_now_us;

static void dev(const char *label, bool named, int rssi, uint8_t alarm, uint8_t cat, uint8_t a) {
    ble_dev_t *d = &sim_ble[sim_ble_n++];
    memset(d, 0, sizeof(*d));
    snprintf(d->label, sizeof(d->label), "%s", label);
    d->named = named;
    d->rssi = d->rssi_max = rssi;
    d->alarm = alarm;
    d->cat = cat;
    d->addr[0] = d->addr[1] = d->addr[2] = a;
    d->pkts = 100;
    d->seen_ms = sim_now_ms - 500;
}

static void s01_start(void) { home_info = false; draw_home(); }
static void s02_info(void) { home_info = true; draw_home(); home_info = false; }

static void s07_bluetooth_list(void) { /* erfundene Umgebung: Namen wie die Petze sie bildet */
    sim_ble_n = 0;
    dev("AirTag", false, -55, 2, BLE_CAT_TRACKER, 1);
    sim_ble[0].since_ms = sim_ble[0].seen_ms - 14 * 60000; /* seit 14 min zu hören */
    dev(TR(S_BLE_APPLE), false, -45, 0, BLE_CAT_NONE, 2);
    dev(ble_company_name(0x0087), false, -63, 0, BLE_CAT_NONE, 4); /* Firmenliste: Garmin */
    dev("Desk Lamp", true, -72, 0, BLE_CAT_NONE, 5);               /* eigener Gerätename */
    dev(ble_company_name(0x0059), false, -80, 0, BLE_CAT_NONE, 3); /* Nordic: irgendein Gerät mit Nordic-Chip */
    dev("SmartTag", false, -90, 1, BLE_CAT_TRACKER, 6);
    sim_ble[sim_ble_n - 1].since_ms = sim_ble[sim_ble_n - 1].seen_ms - 3 * 60000;
    dev("", false, -92, 0, BLE_CAT_NONE, 7);
    dev("", false, -95, 0, BLE_CAT_NONE, 8);
    ble_mode = BLE_LIST;
    draw_ble();
}

static void s08_bluetooth_locate(void) { /* AirTag 03:02:01, -61 dBm, wärmer */
    sim_ble_n = 0;
    dev("AirTag", false, -61, 2, BLE_CAT_TRACKER, 0);
    sim_ble[0].addr[2] = 3, sim_ble[0].addr[1] = 2, sim_ble[0].addr[0] = 1;
    sim_ble[0].since_ms = sim_ble[0].seen_ms - 14 * 60000;
    memcpy(ble_addr, sim_ble[0].addr, 6);
    ble_rate_reset = false;
    ble_fast = -61, ble_slow = -66, ble_pkts = 100, ble_lock_max = -61;
    draw_ble_lock();
}

static void net(const char *ssid, int ch, int rssi, uint8_t o0, uint8_t o1, uint8_t o2, uint8_t last) {
    wifi_net_t *w = &sim_wifi[sim_wifi_n++];
    memset(w, 0, sizeof(*w));
    snprintf(w->ssid, sizeof(w->ssid), "%s", ssid);
    w->channel = ch;
    w->rssi = w->rssi_raw = rssi;
    w->bssid[0] = o0, w->bssid[1] = o1, w->bssid[2] = o2, w->bssid[5] = last;
    w->hits = 100;
    w->seen_us = sim_now_us - 300000;
}

static void wifi_scene(void) { /* erfundene Netze; Adressen mit echten Herstellerkennungen */
    sim_wifi_n = 0;
    net("HomeNet", 1, -41, 0x2C, 0x91, 0xAB, 1);       /* AVM */
    net("Neighbour-5", 6, -63, 0x50, 0xC7, 0xBF, 2);   /* TP-Link */
    net("", 11, -70, 0x02, 0x11, 0x22, 3);             /* verborgen, Zufallsadresse */
    net("Cafe_Guest", 13, -74, 0xF0, 0x9F, 0xC2, 4);   /* Ubiquiti */
    net("Printer-Direct", 6, -79, 0x06, 0x22, 0x33, 5);
    net("Office-24", 1, -83, 0x2C, 0x91, 0xAB, 6);
    net("Upstairs", 9, -88, 0x50, 0xC7, 0xBF, 7);
}

static void s12_wifi_list(void) {
    wifi_scene();
    wifi_mode = BLE_LIST;
    wifi_first = 0;
    draw_wifi();
}

static void s13_wifi_locate(void) { /* HomeNet, Kanal 1, AVM, -52 dBm, gleich */
    wifi_scene();
    memcpy(wifi_bssid, sim_wifi[0].bssid, 6);
    snprintf(wifi_lock_label, sizeof(wifi_lock_label), "%s", sim_wifi[0].ssid);
    sim_wifi[0].rssi_raw = -52;
    wifi_mode = BLE_LOCK;
    ble_rate_reset = false;
    ble_fast = ble_slow = -52, ble_pkts = 100, ble_lock_max = -52;
    draw_wifi_lock();
    wifi_mode = BLE_LIST;
}

static void s09_device_test_start(void) { t_state = T_IDLE; draw_test(); }
static void s10_device_test_switch_off(void) { t_state = T_ASK_OFF; draw_test(); }
static void s11_device_test_result(void) { /* Fund im 2,4-GHz-Band */
    t_state = T_RESULT;
    t_nfind = 1;
    t_find[0] = (t_find_t){.view = 1, .khz = 2440000, .excess = 80};
    draw_test();
}

static const struct { const char *name; void (*draw)(void); } scenes[] = {
    {"01_start", s01_start},
    {"02_info", s02_info},
    {"07_bluetooth_list", s07_bluetooth_list},
    {"08_bluetooth_locate", s08_bluetooth_locate},
    {"09_device_test_start", s09_device_test_start},
    {"10_device_test_switch_off", s10_device_test_switch_off},
    {"11_device_test_result", s11_device_test_result},
    {"12_wifi_list", s12_wifi_list},
    {"13_wifi_locate", s13_wifi_locate},
};

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Aufruf: szenen SPRACHE ZIELORDNER [NAME ...]\n");
        return 2;
    }
    oxo_lang = (uint8_t)atoi(argv[1]);
    static char path[512];
    for (unsigned i = 0; i < sizeof(scenes) / sizeof(scenes[0]); i++) {
        bool want = argc == 3;
        for (int a = 3; a < argc; a++)
            if (!strcmp(argv[a], scenes[i].name)) want = true;
        if (!want) continue;
        snprintf(path, sizeof(path), "%s/%s.ppm", argv[2], scenes[i].name);
        sim_out = path;
        scenes[i].draw();
        printf("%s\n", scenes[i].name);
    }
    return 0;
}

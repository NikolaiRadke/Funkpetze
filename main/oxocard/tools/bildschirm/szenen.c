/* Funkpetze: Szenen für die Bildschirmfotos im README.
 * Bindet oxo_ui.c direkt ein, damit die Szenen den Zustand der Oberfläche setzen können.
 * Aufruf: szenen SPRACHE ZIELORDNER [NAME ...]  (Sprache 0 = de, 1 = en, ...) */
#include "shim.h"
#include "oxo_ui.c"

extern const char *sim_out;
extern ble_dev_t sim_ble[40];
extern int sim_ble_n;
extern uint32_t sim_now_ms;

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

static void s07_bluetooth_list(void) {
    sim_ble_n = 0;
    dev("AirTag", false, -55, 2, BLE_CAT_TRACKER, 1);
    sim_ble[0].since_ms = sim_ble[0].seen_ms - 14 * 60000; /* seit 14 min zu hören */
    dev(TR(S_BLE_APPLE), false, -45, 0, BLE_CAT_NONE, 2);
    dev("Apple", false, -65, 0, BLE_CAT_NONE, 4);
    dev("JBL Tune", true, -75, 0, BLE_CAT_NONE, 5);
    dev("", false, -80, 0, BLE_CAT_NONE, 3);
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

static void s09_device_test_start(void) { t_state = T_IDLE; draw_test(); }
static void s10_device_test_switch_off(void) { t_state = T_ASK_OFF; draw_test(); }
static void s11_device_test_result(void) { /* Fund im 2,4-GHz-Band */
    t_state = T_RESULT;
    t_nfind = 1;
    t_find[0] = (t_find_t){.view = 1, .khz = 2440000, .excess = 80};
    draw_test();
}

static const struct { const char *name; void (*draw)(void); } scenes[] = {
    {"07_bluetooth_list", s07_bluetooth_list},
    {"08_bluetooth_locate", s08_bluetooth_locate},
    {"09_device_test_start", s09_device_test_start},
    {"10_device_test_switch_off", s10_device_test_switch_off},
    {"11_device_test_result", s11_device_test_result},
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

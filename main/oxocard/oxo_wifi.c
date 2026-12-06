/* WLAN-Liste für die Funkpetze. Passiver Scan: Auf jedem Kanal wird 120 ms auf Beacons
 * gehört (Router senden sie etwa alle 100 ms), ein Durchlauf über Kanal 1-13 dauert so
 * rund 1,6 s. Die Petze sendet dabei nichts. Netze, die 15 s nicht mehr gehört wurden,
 * fallen aus der Liste. */
#include "oxo_wifi.h"
#include "esp_event.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETS 32
#define KEEP_US  15000000

static wifi_net_t nets[MAX_NETS];
static int nnets;
static volatile bool scan_done, scan_ok;
static int64_t last_full_us;
static bool active, registered;
static uint8_t focus; /* 0 = alle Kanäle */

static void on_scan_done(void *arg, esp_event_base_t base, int32_t id, void *data) {
    scan_ok = data && ((wifi_event_sta_scan_done_t *)data)->status == 0;
    scan_done = true;
}

static void start_scan(void) {
    wifi_scan_config_t c = {0};
    c.show_hidden = true;
    c.scan_type = WIFI_SCAN_TYPE_PASSIVE;
    c.scan_time.passive = 120;
    c.channel = focus;
    scan_done = scan_ok = false;
    if (esp_wifi_scan_start(&c, false) != ESP_OK) scan_done = true; /* beim nächsten Poll erneut */
}

void wifi_list_begin(void) {
    if (!registered) {
        esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_SCAN_DONE, on_scan_done, NULL);
        registered = true;
    }
    esp_wifi_set_promiscuous(false);
    esp_wifi_set_mode(WIFI_MODE_STA);      /* Scannen geht nur als Station; verbunden wird nie */
    esp_wifi_set_country_code("DE", false); /* Kanäle 1-13 */
    focus = 0; /* die Liste bleibt: das Spektrum beschriftet damit seine Kanäle */
    active = true;
    start_scan();
}

void wifi_list_end(void) {
    if (!active) return;
    active = false;
    esp_wifi_scan_stop();
    esp_wifi_clear_ap_list();
    esp_wifi_set_mode(WIFI_MODE_NULL);
}

static void merge(const wifi_ap_record_t *r, int64_t now) {
    int i;
    for (i = 0; i < nnets; i++)
        if (!memcmp(nets[i].bssid, r->bssid, 6)) break;
    if (i == nnets) {
        if (nnets == MAX_NETS) { /* voll: das am längsten nicht gehörte ersetzen */
            i = 0;
            for (int j = 1; j < nnets; j++)
                if (nets[j].seen_us < nets[i].seen_us) i = j;
        } else
            nnets++;
        memcpy(nets[i].bssid, r->bssid, 6);
        nets[i].rssi = r->rssi;
        nets[i].hits = 0;
    } else /* glätten, damit die Balken nicht springen */
        nets[i].rssi = (int8_t)((nets[i].rssi * 2 + r->rssi + (r->rssi < nets[i].rssi ? -1 : 1)) / 3);
    nets[i].rssi_raw = r->rssi;
    nets[i].hits++;
    memcpy(nets[i].ssid, r->ssid, 32);
    nets[i].ssid[32] = 0;
    nets[i].channel = r->primary;
    nets[i].seen_us = now;
}

void wifi_list_poll(void) {
    if (!active || !scan_done) return;
    uint16_t n = 0;
    esp_wifi_scan_get_ap_num(&n);
    if (n > MAX_NETS) n = MAX_NETS;
    wifi_ap_record_t *rec = NULL;
    if (n) {
        rec = heap_caps_malloc(n * sizeof(*rec), MALLOC_CAP_SPIRAM);
        if (!rec) rec = malloc(n * sizeof(*rec));
    }
    int64_t now = esp_timer_get_time();
    if (rec && esp_wifi_scan_get_ap_records(&n, rec) == ESP_OK)
        for (int i = 0; i < n; i++) merge(&rec[i], now);
    if (scan_ok && !focus) last_full_us = now;
    esp_wifi_clear_ap_list(); /* Rest der Treiberliste freigeben (mehr als MAX_NETS oder Fehler) */
    free(rec);
    for (int i = 0; i < nnets && !focus;) /* lange nicht gehört: raus (nicht beim Peilen) */
        if (now - nets[i].seen_us > KEEP_US) nets[i] = nets[--nnets];
        else i++;
    start_scan();
}

static int by_rssi(const void *a, const void *b) {
    return ((const wifi_net_t *)b)->rssi - ((const wifi_net_t *)a)->rssi;
}

int wifi_snapshot(wifi_net_t *out, int max) {
    int n = nnets < max ? nnets : max;
    memcpy(out, nets, n * sizeof(*out));
    qsort(out, n, sizeof(*out), by_rssi);
    return n;
}

bool wifi_get(const uint8_t bssid[6], wifi_net_t *out) {
    for (int i = 0; i < nnets; i++)
        if (!memcmp(nets[i].bssid, bssid, 6)) {
            *out = nets[i];
            return true;
        }
    return false;
}

void wifi_list_focus(uint8_t channel) {
    if (focus == channel || !active) return;
    focus = channel;
    esp_wifi_scan_stop(); /* laufenden Durchlauf abbrechen, der nächste nimmt den neuen Kanal */
    scan_done = true;
}

int64_t wifi_last_full_us(void) { return last_full_us; }

int wifi_channel_info(int channel, int64_t max_age_us, wifi_net_t *best) {
    int64_t now = esp_timer_get_time();
    int count = 0;
    for (int i = 0; i < nnets; i++) {
        if (nets[i].channel != channel || now - nets[i].seen_us > max_age_us) continue;
        if (!count || nets[i].rssi > best->rssi) *best = nets[i];
        count++;
    }
    return count;
}

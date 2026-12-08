/* Funkpetze: Nachbildung des Oxocard-Displays am PC.
 * Bildaufbau wie in oxo_lcd.c (Zeilenfunktion, darüber Texte; Schriftcode wird beim Bauen
 * aus oxo_lcd.c herausgeschnitten), alle übrigen Firmware-Schnittstellen tun nichts.
 * Ausgabe: PPM in doppelter Größe (480 x 480), Farben wie bisherige Bilder (RGB565 << 3/2). */
#include "shim.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "oxo_lcd.h"
#include "oxo_ble.h"
#include "oxo_wifi.h"
#include "oxo_radio.h"
bool spectrum_fft_init(void) { return true; }
#include "font.h"
#include "font2.h"
#include "lcd_text.inc"
static uint16_t fb[LCD_H][LCD_W];
const char *sim_out = "bild.ppm";
void lcd_render(lcd_row_fn fill, void *ctx, const lcd_text_t *texts, int count) {
    for (int y = 0; y < LCD_H; y++) {
        uint16_t *row = fb[y];
        fill(row, y, ctx);
        for (int t = 0; t < count; t++) text_row(row, y, &texts[t]);
    }
    FILE *f = fopen(sim_out, "wb");
    fprintf(f, "P6\n%d %d\n255\n", LCD_W * 2, LCD_H * 2);
    for (int y = 0; y < LCD_H * 2; y++)
        for (int x = 0; x < LCD_W * 2; x++) {
            uint16_t c = fb[y / 2][x / 2];
            unsigned char px[3] = {(c >> 11) << 3, ((c >> 5) & 63) << 2, (c & 31) << 3};
            fwrite(px, 1, 3, f);
        }
    fclose(f);
}
void lcd_render_async(lcd_row_fn fill, void *ctx, const lcd_text_t *texts, int count) { lcd_render(fill, ctx, texts, count); }
void lcd_wait(void) {}
bool lcd_init(void) { return true; }
void lcd_rf_lock(void) {}
void lcd_rf_unlock(void) {}
/* Bluetooth-Daten setzt das Szenario */
ble_dev_t sim_ble[40]; int sim_ble_n; uint32_t sim_now_ms = 3600000; /* eine Stunde nach dem Start */
int ble_snapshot(ble_dev_t *out, int max) { int n = sim_ble_n < max ? sim_ble_n : max; memcpy(out, sim_ble, n * sizeof(*out)); return n; }
bool ble_get(const uint8_t addr[6], ble_dev_t *out) { for (int i = 0; i < sim_ble_n; i++) if (!memcmp(sim_ble[i].addr, addr, 6)) { *out = sim_ble[i]; return true; } return false; }
uint32_t ble_now_ms(void) { return sim_now_ms; }
const char *ble_status(void) { return NULL; }
/* übrige Firmware-Schnittstellen: tun nichts */
bool ble_scan_start(void) { return true; } void ble_scan_stop(void) {} void ble_shutdown(void) {}
uint32_t ble_scan_responses(void) { return 0; }
void wifi_list_begin(void) {} void wifi_list_end(void) {} void wifi_list_poll(void) {}
/* WLAN-Daten setzt das Szenario */
wifi_net_t sim_wifi[32]; int sim_wifi_n;
int wifi_snapshot(wifi_net_t *o, int m) { int n = sim_wifi_n < m ? sim_wifi_n : m; memcpy(o, sim_wifi, n * sizeof(*o)); return n; }
bool wifi_get(const uint8_t b[6], wifi_net_t *o) { for (int i = 0; i < sim_wifi_n; i++) if (!memcmp(sim_wifi[i].bssid, b, 6)) { *o = sim_wifi[i]; return true; } return false; }
void wifi_list_focus(uint8_t c) { (void)c; } int64_t wifi_last_full_us(void) { return 0; }
int wifi_channel_info(int c, int64_t a, wifi_net_t *b) { (void)c; (void)a; (void)b; return 0; }
void oxo_radio_tune(unsigned m) { (void)m; } void oxo_radio_gain(unsigned c) { (void)c; }
unsigned oxo_radio_gain_max(void) { return 72; } void oxo_radio_agc(void) {} void oxo_radio_release(void) {}
void oxo_radio_after_bt(void) {} bool oxo_radio_capture(unsigned n, unsigned r, const uint32_t **w) { (void)n; (void)r; (void)w; return false; }
void oxo_radio_defaults(void) {} void oxo_radio_filter(int c) { (void)c; }
SemaphoreHandle_t oxo_radio_lock;
void oxo_reply(const char *t, int l) { (void)t; (void)l; }
volatile int64_t oxo_host_seen_us; float oxo_cap_us[OXO_CAP_STEPS];
int64_t sim_now_us = 100000000; int64_t esp_timer_get_time(void) { return sim_now_us; }
int16_t dsps_fft_w_table_sc16[2048];
/* FreeRTOS, NVS, GPIO, Speicher */
QueueHandle_t xQueueCreate(int n, int s) { (void)n; (void)s; return (void *)1; }
BaseType_t xQueueReceive(QueueHandle_t q, void *b, TickType_t t) { (void)q; (void)b; (void)t; return 0; }
BaseType_t xQueueSend(QueueHandle_t q, const void *b, TickType_t t) { (void)q; (void)b; (void)t; return 1; }
BaseType_t xSemaphoreTake(SemaphoreHandle_t s, TickType_t t) { (void)s; (void)t; return 1; }
BaseType_t xSemaphoreGive(SemaphoreHandle_t s) { (void)s; return 1; }
void vTaskDelay(TickType_t t) { (void)t; } void vTaskDelete(TaskHandle_t t) { (void)t; }
BaseType_t xTaskCreate(void (*f)(void *), const char *n, uint32_t s, void *a, int p, TaskHandle_t *h) { (void)f; (void)n; (void)s; (void)a; (void)p; (void)h; return 1; }
BaseType_t xTaskCreatePinnedToCore(void (*f)(void *), const char *n, uint32_t s, void *a, int p, TaskHandle_t *h, int c) { (void)f; (void)n; (void)s; (void)a; (void)p; (void)h; (void)c; return 1; }
esp_err_t nvs_open(const char *n, int m, nvs_handle_t *h) { (void)n; (void)m; (void)h; return 1; }
esp_err_t nvs_get_u8(nvs_handle_t h, const char *k, uint8_t *v) { (void)h; (void)k; (void)v; return 1; }
esp_err_t nvs_set_u8(nvs_handle_t h, const char *k, uint8_t v) { (void)h; (void)k; (void)v; return 1; }
esp_err_t nvs_commit(nvs_handle_t h) { (void)h; return 0; } void nvs_close(nvs_handle_t h) { (void)h; }
esp_err_t gpio_config(const gpio_config_t *c) { (void)c; return 0; } int gpio_get_level(int p) { (void)p; return 1; }
/* Speicher wie am Gerät gemeldet (Dez. 2026): 78 kB intern, 1,9 MB PSRAM frei */
size_t heap_caps_get_free_size(uint32_t c) { return c == MALLOC_CAP_SPIRAM ? 1950 * 1024 : 78 * 1024; }
size_t heap_caps_get_total_size(uint32_t c) { return c == MALLOC_CAP_SPIRAM ? 2048 * 1024 : 300 * 1024; }

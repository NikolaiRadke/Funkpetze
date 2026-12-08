#include "oxo_lcd.h"
#include "font.h"
#include "font2.h"
#include <string.h>
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_heap_caps.h"
#include "esp_lcd_io_spi.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_lcd_panel_st7789.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define PIN_MOSI 13
#define PIN_SCLK 14
#define PIN_CS   15
#define PIN_DC   27
#define PIN_RST  4
#define PIN_BL   19

/* Ausrichtung wie Adafruit setRotation(3) im Make-Beispiel "Joysticktest"
 * (MADCTL MX|MV, kein Versatz). Steht das Bild auf dem Kopf: beide MIRROR
 * umdrehen. Sind Rot und Blau vertauscht: LCD_BGR auf 1. */
#define LCD_SWAP_XY  1
#define LCD_MIRROR_X 1
#define LCD_MIRROR_Y 0
#define LCD_BGR      0
#define LCD_GAP_X    0
#define LCD_GAP_Y    0

#define STRIP 16
#define LCD_SPI_HZ 40000000

static esp_lcd_panel_handle_t panel;
static SemaphoreHandle_t job_free, job_ready, rf_mutex; /* Zeichnen auf Kern 0, siehe unten */
static void render_task(void *arg);
static uint16_t *strip, *strips[2]; /* zwei Streifen: einer wird gefüllt, der andere gesendet */
static SemaphoreHandle_t done;

static bool IRAM_ATTR on_done(esp_lcd_panel_io_handle_t io, esp_lcd_panel_io_event_data_t *e, void *ctx) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(done, &woken);
    return woken == pdTRUE;
}

bool lcd_init(void) {
    gpio_config_t bl = {.pin_bit_mask = 1ULL << PIN_BL, .mode = GPIO_MODE_OUTPUT};
    gpio_config(&bl);
    gpio_set_level(PIN_BL, 0);

    spi_bus_config_t bus = {
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LCD_W * STRIP * 2 + 16,
    };
    if (spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO) != ESP_OK) return false;

    done = xSemaphoreCreateBinary();
    esp_lcd_panel_io_handle_t io;
    esp_lcd_panel_io_spi_config_t io_cfg = {
        .cs_gpio_num = PIN_CS,
        .dc_gpio_num = PIN_DC,
        .spi_mode = 0,
        .pclk_hz = LCD_SPI_HZ,
        .trans_queue_depth = 4,
        .on_color_trans_done = on_done,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };
    if (esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST, &io_cfg, &io) != ESP_OK) return false;

    esp_lcd_panel_dev_config_t dev = {
        .reset_gpio_num = PIN_RST,
        .rgb_ele_order = LCD_BGR ? LCD_RGB_ELEMENT_ORDER_BGR : LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16,
    };
    if (esp_lcd_new_panel_st7789(io, &dev, &panel) != ESP_OK) return false;
    esp_lcd_panel_reset(panel);
    esp_lcd_panel_init(panel);
    esp_lcd_panel_invert_color(panel, true);
    esp_lcd_panel_swap_xy(panel, LCD_SWAP_XY);
    esp_lcd_panel_mirror(panel, LCD_MIRROR_X, LCD_MIRROR_Y);
    esp_lcd_panel_set_gap(panel, LCD_GAP_X, LCD_GAP_Y);

    strips[0] = heap_caps_malloc(LCD_W * STRIP * 2, MALLOC_CAP_DMA);
    strips[1] = heap_caps_malloc(LCD_W * STRIP * 2, MALLOC_CAP_DMA);
    if (!strips[0] || !strips[1]) return false;
    strip = strips[0];
    memset(strip, 0, LCD_W * STRIP * 2);
    for (int y = 0; y < LCD_H; y += STRIP) {
        esp_lcd_panel_draw_bitmap(panel, 0, y, LCD_W, y + STRIP, strip);
        xSemaphoreTake(done, portMAX_DELAY);
    }
    job_free = xSemaphoreCreateBinary();
    job_ready = xSemaphoreCreateBinary();
    rf_mutex = xSemaphoreCreateMutex();
    xSemaphoreGive(job_free);
    xTaskCreatePinnedToCore(render_task, "lcd", 3072, NULL, 2, NULL, 0); /* vor der FFT auf Kern 0: Zeichnen wartet meist auf den DMA, die FFT füllt die Lücken */
    esp_lcd_panel_disp_on_off(panel, true);
    /* Hintergrundlicht ohne PWM: dauerhaft an, damit es nicht ins Spektrum streut. */
    gpio_set_level(PIN_BL, 1);
    return true;
}

/* UTF-8 -> Index in font_bits (ASCII 32..126, danach die Zeichen aus font_extra_cp in font.h;
 * font2.h hat dieselbe Reihenfolge) */
#define extra_cp font_extra_cp
static int next_glyph(const char **p) {
    const unsigned char *s = (const unsigned char *)*p;
    if (!*s) return -1;
    unsigned cp;
    if (s[0] < 0x80) {
        cp = s[0];
        *p += 1;
    } else if ((s[0] & 0xe0) == 0xc0 && s[1]) {
        cp = ((s[0] & 0x1f) << 6) | (s[1] & 0x3f);
        *p += 2;
    } else {
        *p += 1;
        return '?' - 32;
    }
    if (cp >= 32 && cp < 127) return cp - 32;
    for (unsigned j = 0; j < sizeof(extra_cp) / sizeof(extra_cp[0]); j++)
        if (extra_cp[j] == cp) return 95 + j;
    return '?' - 32;
}

/* scale 1: kleine Schrift 7x13; scale 2: große Schrift 13x24; scale 3: große, doppelt */
int lcd_text_width(const char *s, int scale) {
    int n = 0;
    while (next_glyph(&s) >= 0) n++;
    return scale == 1 ? n * (FONT_W + 1) : n * (FONT2_W + 1) * (scale - 1);
}

static void text_row(uint16_t *row, int y, const lcd_text_t *t) {
    bool big = t->scale >= 2;
    int mul = big ? t->scale - 1 : 1, h = big ? FONT2_H : FONT_H, w = big ? FONT2_W : FONT_W;
    int line = (y - t->y) / mul;
    if (y < t->y || line >= h) return;
    const char *p = t->text;
    int x = t->x, g;
    while ((g = next_glyph(&p)) >= 0) {
        uint16_t bits = big ? font2_bits[g][line] : (uint16_t)(font_bits[g][line] << 8);
        for (int c = 0; c < w; c++)
            if (bits & (0x8000 >> c))
                for (int s = 0; s < mul; s++) {
                    int px = x + c * mul + s;
                    if (px >= 0 && px < LCD_W) row[px] = t->color;
                }
        x += (w + 1) * mul;
        if (x >= LCD_W) break;
    }
}

/* ---- Zeichnen auf Kern 0 ----
 * Die Messung (Kern 1) übergibt einen Zeichenauftrag und misst weiter; ein eigener Task auf
 * Kern 0 füllt die Streifen und schickt sie zum Display. Der Auftrag bringt eine Kopie der
 * Texte mit. Während eines Mitschnitts läuft kein SPI-Takt: Mitschnitt und Streifen-
 * übertragung teilen sich den Riegel rf_mutex (lcd_rf_lock/unlock). */
#define MAX_TEXTS 24
typedef struct {
    lcd_row_fn fill;
    void *ctx;
    lcd_text_t texts[MAX_TEXTS];
    int count;
} job_t;
static job_t job;

/* Die Messung meldet ihren Wunsch an (rf_want). Das Zeichnen gibt den Riegel nach jedem
 * Streifen frei; wartet die Messung, lässt es ihr den Vortritt, statt sofort wieder
 * zuzugreifen. Sonst bekäme die Messung den Riegel erst nach dem ganzen Bild. */
static volatile bool rf_want;
void lcd_rf_lock(void) {
    if (!rf_mutex) return;
    rf_want = true;
    xSemaphoreTake(rf_mutex, portMAX_DELAY);
}
void lcd_rf_unlock(void) {
    if (!rf_mutex) return;
    rf_want = false;
    xSemaphoreGive(rf_mutex);
}
static void spi_lock(void) {
    while (rf_want && xSemaphoreGetMutexHolder(rf_mutex) == NULL) esp_rom_delay_us(2);
    xSemaphoreTake(rf_mutex, portMAX_DELAY);
}
static void spi_unlock(void) {
    xSemaphoreGive(rf_mutex);
}

static void render_now(const job_t *j) {
    /* Abwechselnd zwei Streifenpuffer: Während der eine per DMA zum Display läuft, wird der
     * nächste berechnet. Die Übertragung hält den Funk-Riegel. */
    bool busy = false;
    for (int y0 = 0, k = 0; y0 < LCD_H; y0 += STRIP, k ^= 1) {
        uint16_t *buf = strips[k];
        for (int r = 0; r < STRIP; r++) {
            uint16_t *row = buf + r * LCD_W;
            int y = y0 + r;
            j->fill(row, y, j->ctx);
            for (int t = 0; t < j->count; t++) text_row(row, y, &j->texts[t]);
            for (int x = 0; x < LCD_W; x++) row[x] = (uint16_t)((row[x] >> 8) | (row[x] << 8));
        }
        if (busy) {
            xSemaphoreTake(done, portMAX_DELAY); /* vorigen Streifen abwarten */
            spi_unlock();
        }
        spi_lock();
        esp_lcd_panel_draw_bitmap(panel, 0, y0, LCD_W, y0 + STRIP, buf);
        busy = true;
    }
    if (busy) {
        xSemaphoreTake(done, portMAX_DELAY);
        spi_unlock();
    }
}

static void render_task(void *arg) {
    for (;;) {
        xSemaphoreTake(job_ready, portMAX_DELAY);
        render_now(&job);
        xSemaphoreGive(job_free);
    }
}

void lcd_render_async(lcd_row_fn fill, void *ctx, const lcd_text_t *texts, int count) {
    xSemaphoreTake(job_free, portMAX_DELAY); /* voriger Auftrag fertig */
    job.fill = fill;
    job.ctx = ctx;
    job.count = count > MAX_TEXTS ? MAX_TEXTS : count < 0 ? 0 : count;
    if (job.count) memcpy(job.texts, texts, job.count * sizeof(lcd_text_t));
    xSemaphoreGive(job_ready);
}

void lcd_wait(void) {
    xSemaphoreTake(job_free, portMAX_DELAY);
    xSemaphoreGive(job_free);
}

void lcd_render(lcd_row_fn fill, void *ctx, const lcd_text_t *texts, int count) {
    lcd_render_async(fill, ctx, texts, count);
    lcd_wait();
}

/* Oxocard Connect: ST7789VW 240x240 an SPI2 (MOSI 13, SCLK 14, CS 15, DC 27, RST 4, Licht 19).
 * Das Bild wird zeilenweise erzeugt und in Streifen übertragen; ein Bildspeicher
 * für den ganzen Schirm ist nicht nötig. */
#pragma once
#include <stdint.h>
#include <stdbool.h>

#define LCD_W 240
#define LCD_H 240

/* RGB565 */
#define RGB(r, g, b) ((uint16_t)((((r) & 0xf8) << 8) | (((g) & 0xfc) << 3) | ((b) >> 3)))

typedef struct {
    int16_t x, y;
    uint8_t scale;
    uint16_t color;
    char text[40];
} lcd_text_t;

/* Füllt eine Zeile (LCD_W Pixel, RGB565 in CPU-Byte-Reihenfolge). */
typedef void (*lcd_row_fn)(uint16_t *row, int y, void *ctx);

bool lcd_init(void);
/* Zeichnet den ganzen Schirm: Hintergrund per Zeilenfunktion, darüber Texte.
 * Kehrt erst zurück, wenn alle SPI-Übertragungen beendet sind. */
void lcd_render(lcd_row_fn row, void *ctx, const lcd_text_t *texts, int count);
/* Wie lcd_render, kehrt aber sofort zurück; gezeichnet wird auf Kern 0. Wer danach Daten
 * ändert, die die Zeilenfunktion liest, ruft vorher lcd_wait(). Texte werden kopiert. */
void lcd_render_async(lcd_row_fn row, void *ctx, const lcd_text_t *texts, int count);
void lcd_wait(void);
/* Riegel zwischen Funkmessung und SPI-Übertragung */
void lcd_rf_lock(void);
void lcd_rf_unlock(void);
int lcd_text_width(const char *s, int scale);

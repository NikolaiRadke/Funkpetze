/* Funkpetze 1.3 – Oberfläche für die Oxocard Connect (Entwicklungsstände siehe unten)
 *
 * 2.0 = Signalverarbeitung exakt wie Stufe 1.0 (Werksfilter, Verstärkung 40,
 * Maximum über die energiereichsten Blöcke). Geändert gegenüber 1.0 nur:
 * große Schrift und ohne Mobilfunk-Bänder B1/B7.
 * 2.1: Peilen. Im Spektrum Mitte kurz: Marker auf eine Spitze setzen (links/rechts
 * springt von Spitze zu Spitze), Mitte kurz: festlegen und nur noch deren Pegel als
 * großen Balken zeigen. Mitte lang: zurück. Übersicht jetzt über Mitte lang.
 * 2.2: Beim Peilen im 2,4-GHz-Band stimmt die Petze so um, dass die Peilfrequenz 4 MHz
 * neben der Mitte liegt, also im Durchlassbereich des Werksfilters (~±11 MHz).
 * DECT bleibt unverändert.
 * 2.3: Bild nutzt die volle Breite. DECT zeigt nur den sauberen Bereich 1879-1901 MHz,
 * 2,4 GHz wird aus vier 20-MHz-Abschnitten (2412/2432/2452/2472) zusammengesetzt.
 * 2.4: 2,4 GHz zeigt das ganze ISM-Band 2400-2484 MHz.
 * 2.6: Bluetooth unterscheidet bei Find My (AirTag & Co.) "vom Besitzer getrennt" (rot)
 *      von "beim Besitzer" (neutral); Tile/SmartTag gelb, da Zustand nicht erkennbar.
 * 2.7: Bluetooth-Peilen. Auf der Bluetooth-Seite Mitte kurz: Gerät auswählen (hoch/runter),
 *      Mitte kurz: nur noch dessen Signalstärke als großen Balken zeigen. Mitte: zurück.
 * 2.8: Bluetooth mit automatischer Verstärkung (vorher blieb die feste SDR-Verstärkung
 *      stehen), Signalstärke ohne Rundungsfehler geglättet, beim Peilen Meldungen/s.
 * 2.9: Beim Auswählen bleibt die Bluetooth-Liste stehen (nur Werte frisch), Rollbalken.
 * 3.0: Aktiver Bluetooth-Scan: Geräte nennen ihren Namen (Petze sendet dafür kurze Anfragen).
 * 3.1: Funkteil wird für Bluetooth in den Werkszustand gesetzt (SDR schaltete den Sender
 *      ab, deshalb kamen keine Scan-Antworten). Oben: Zahl der Scan-Antworten.
 * 3.2: Bluetooth-Peilen zeigt Entfernungsstufe (FERN/MITTEL/NAH/SEHR NAH) und Trend
 *      wärmer/kälter statt einer dBm-Zahl.
 * 3.3: Bluetooth-Liste zeigt Signalbalken (1-4, Farbe der Entfernungsstufe) statt dBm.
 * 3.4: Entfernungsstufen FERN/MITTEL/NAH/SEHR NAH (statt WEIT/IM RAUM).
 * 3.5: Fünfte Stufe: NAH -70..-60, SEHR NAH -60..-48, HIER! ab -48 dBm; Liste mit 5 Balken.
 * 3.6: Bluetooth-Geräte, die seit 5 s schweigen, werden grau, rutschen nach unten und lösen
 *      keinen Alarm mehr aus (nach 30 s verschwinden sie wie bisher).
 * 3.7: Gerätetest (Seite hinter Bluetooth): erst Gerät an messen, Petze meldet, wann es
 *      ausgeschaltet werden soll, dann aus messen, Ergebnis.
 * 3.8: Gerätetest misst an/aus/an (je ab 10 s), Fund muss in beiden An-Messungen kräftig
 *      sein; bis zu 5 Funde; "FUNKT, wenn EIN" / "kein Unterschied".
 * 3.9: Gerätetest-Ergebnis nur noch mit Band und Hinweis (keine Frequenzliste: im Nahbereich
 *      erzeugt ein starker Sender Spiegelbilder an falschen Frequenzen).
 * 3.10: Gerätetest wertet die Belegung aus (wie oft funkt es an dieser Stelle) statt des
 *       Höchstwerts; ein einzelner Funkstoß löst keinen Fund mehr aus.
 * 3.10b: Messversion: Treffer ab 10 dB; bei "kein Unterschied" beste Stelle mit Belegungsplus.
 * 3.10c: Befehl OXOCOLS für das Messskript petze_geraetetest.py.
 * 3.11: Gerätetest wertet kanalbreite Fenster aus (laute Funkstöße, z-Wert), kalibriert an
 *       Hotspot-Messung und Gegenproben.
 * 3.12: Messzeile im Gerätetest wieder entfernt (3.11 auf der Oxocard bestätigt).
 * 3.13: Startseite (Name, Version, blättern) als eigene Seite im Seitenkreis statt Startbild.
 * 3.14: Mitte auf der Startseite: Autor, Projektseite, freier Speicher.
 * 1.0 (= 3.15): erste Veröffentlichung; Infoseite nennt ESP-SDR.
 * 1.0: auch Sprachen (Deutsch, Englisch): Texte in oxo_text.h, Wahl mit hoch/runter auf der
 *      Startseite, im Flash gespeichert.
 * 1.0: Startbild mit Maskottchen (splash.svg -> mksplash.py -> splash.h), 2,5 s.
 * 1.1: PSRAM (2 MB) und 8 MB Flash der Oxocard genutzt; Infoseite zeigt RAM und PSRAM.
 * 1.1: Schneller: Display mit zwei Streifenpuffern (45 -> 31 ms), eine Kalibrierung für das
 *      ganze 2,4-GHz-Band (Umstimmen 69 -> 3 ms), Gleichanteil je FFT-Block abgezogen.
 *      Entwicklerseite mit Messzeiten: Startseite, Mitte (Info), dann runter.
 * 1.1: DECT aus zwei Abschnitten (1882/1902 MHz) statt einem (1890): Der Störblock, der
 *      1879-1895 MHz wie DECT-Betrieb aussehen ließ, liegt jetzt außerhalb des Bildes.
 *      Grenze bei 1892 MHz, damit kein Punkt weiter als 10 MHz neben seiner Abstimmung liegt.
 * 1.1: Mitschnitt schneller: Prüfwerte nur noch als Stichprobe (jede 64. Stelle) statt jedes Wort.
 * 1.1: Fußzeile im Spektrum ruhiger: neue Spitze höchstens alle 0,5 s, „ruhig“ erst nach 2 s.
 * 1.1: Zwei Kerne: Spektrum und Peilen werden auf Kern 0 gezeichnet, während Kern 1 schon
 *      weitermisst; SPI-Übertragung und Mitschnitt schließen sich gegenseitig aus.
 * 1.1: Beim Verlassen der Bluetooth-Seite Bluetooth ganz aus und WLAN-Treiber neu: beseitigt
 *      den Gleichspannungsversatz (Hügel an den Abschnittsmitten), den es seit 2.6 gab.
 * 1.2: Sprachen Französisch, Italienisch, Spanisch; Schrift um deren Akzente und ¡¿ erweitert
 *      (Großbuchstaben mit Akzent etwas kleiner, damit der Akzent in die Zelle passt).
 * 1.2: 2,4 GHz, Auswahlmodus: Name des stärksten WLANs auf dem Kanal an der Markierung
 *      (bei jedem Betreten des Auswahlmodus ein WLAN-Scan, ~2 s).
 * 1.2: WLAN-Seite nach Bluetooth: Netze in der Nähe mit Kanal und Signalbalken (passiver
 *      Scan, die Petze sendet nichts); ein Netz lässt sich wie ein Bluetooth-Gerät peilen.
 * 1.2: Auswahlmodus: hoch/runter springt von Kanal zu Kanal (DECT 0-9, WLAN 1-13), auch
 *      ohne Spitze; Fußzeile zeigt Kanal und Mittenfrequenz, Peilen nimmt die genaue Mitte.
 * 1.2: Skalenstriche unter dem Spektrum alle grau (die weißen sahen wie Signale aus).
 * 1.2: FFT auf Kern 0: Kern 1 schneidet mit und wählt die Blöcke, Kern 0 rechnet.
 * 1.2: Bluetooth-Seite ohne „BT startet ...“ (stand über den ersten Geräten).
 * 1.2: DECT-Kalibrierung je Abstimmung gemerkt und zurückgeladen statt neu gemessen
 *      (rx_recalibrate_cached): DECT 67 -> 43 ms je Bild, Peilen unverändert gut.
 * 1.3: Bluetooth: Gerätekategorie (Tracker, Sensor, Beacon) klein rechts in der Liste und
 *      in der Peilzeile; unbekannte nur beim Peilen. Nichts wird ausgeblendet (oxo_ble_cat.c).
 *      Gerätetest: Hinweis "Stecker ziehen" entfernt, Ausschalten genügt.
 * 1.3: Bluetooth- und WLAN-Liste und ihre Peilung: angewählter Name läuft durch, wenn er nicht passt.
 * 1.3: Spektrum-Peilung auf 2,4 GHz nennt das stärkste Netz auf dem Kanal und seinen Hersteller.
 * 1.3: Gerätetest prüft zusätzlich 2484-2500 MHz über dem WLAN-Band (ein Abschnitt, ohne LTE).
 * 1.3: Seite LTE B7 wird "2,5 GHz/B7" (2484-2570 MHz, Linie bei 2500): keine Lücke über dem
 *      WLAN-Band (nRF24 bis 2525 MHz). Auswahlmodus: hoch/runter geht hinter dem letzten Kanal
 *      frei weiter (2,4 GHz 5 MHz, sonst 1 MHz).
 * 1.3: Seiten LTE B1 und LTE B7 (Uplink 1920-1980 / 2500-2570 MHz): sendende Handys in der Nähe,
 *      nur Ansicht; Gerätetest prüft weiter nur DECT und 2,4 GHz und sagt das auf der Startseite.
 * 2.5: Speicher optimiert (WLAN-/BLE-Puffer, FFT bis 1024), sonst wie BLE-Test.
 * BLE-Test: dritte Seite "Bluetooth" (links/rechts hinter 2,4 GHz). Dort ruht das SDR,
 * stattdessen läuft ein passiver BLE-Scan über den Bluetooth-Empfänger des ESP32.
 *
 * Spektrum mit Wasserfall und Spitzenwert-Halten für mehrere Bänder sowie
 * eine Übersicht, die alle Bänder reihum misst. Bedienung per Joystick:
 *   links/rechts  Band wählen
 *   hoch/runter   Verstärkung
 *   Mitte kurz    Ansicht wechseln (Spektrum <-> Übersicht)
 *   Mitte lang    Spitzenwerte löschen
 * Solange der PC (ESP-WebSDR) Befehle schickt, gehört ihm das Funkteil.
 */
#include "oxo_radio.h"
#include "oxo_lcd.h"
#include "oxo_ble.h"
#include "oxo_wifi.h"
#include "oxo_oui.h"
#include "oxo_text.h"
#include "splash.h"
#include "nvs.h"
#include "esp_heap_caps.h"
#include "spectrum_fft.h"
#include "spectrum_math.h"
#include "spectrum.h"
#include "dsps_fft2r.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Eine Abstimmung des Empfängers */
typedef struct {
    const char *name;
    const char *what;
    unsigned mhz;  /* Mittenfrequenz */
    unsigned rate; /* 0 = 80 MS/s, 1 = 40 MS/s */
} band_t;

/* ---------- Ansichten: hier ergänzen oder ändern ----------
 * Das Werksfilter lässt nur ~±11 MHz um die Abstimmung ungedämpft durch. Jede Ansicht
 * zeigt deshalb nur diesen sauberen Teil, gestreckt auf die volle Breite; breitere
 * Bereiche werden aus mehreren Abstimmungen (je 40 MS/s, je 20 MHz) zusammengesetzt. */
typedef struct {
    const char *name;
    int lo_khz, hi_khz;   /* angezeigter Bereich */
    int nseg;             /* Abschnitte, gleich breit, je eigene Abstimmung */
    unsigned seg_mhz[6];  /* Mitte je Abschnitt */
    int caps;             /* Aufnahmen je Abschnitt und Bild */
    int split_khz;        /* 0 = gleich breite Abschnitte, sonst Grenze zwischen zweien */
    int line_khz;         /* 0 = keine, sonst senkrechte Trennlinie bei dieser Frequenz */
} view_t;

static const view_t bands[] = {
    /* DECT aus zwei Abschnitten: Bei DECT entsteht im Empfänger ein zeitweiliger, etwa 18 MHz
     * breiter Störblock, der 2,2-mal so schnell wandert wie die Abstimmung (gemessen: bei
     * 1885/1890/1895 MHz liegt er bei <1883 / 1877-1895 / 1890-1906 MHz). Mit nur einer
     * Abstimmung lag er immer im Bild. 1882 MHz schiebt ihn unter 1877, 1902 über 1903.
     * Grenze bei 1892 MHz: so liegt jeder Punkt höchstens 10 MHz neben seiner Abstimmung
     * (bei ±11-12 MHz dämpft das Filter schon ~3 dB, gemessen) und Kanal 4 (1890,4) ganz links. */
    {"DECT", 1879000, 1901000, 2, {1882, 1902}, 8, 1892000, 0},
    /* ganzes ISM-Band 2400-2483,5 MHz: fünf Abschnitte zu 16,8 MHz, jeder Rand höchstens
     * 8,8 MHz von seiner Abstimmung entfernt (sauberer Filterbereich ~±11 MHz) */
    {"2,4 GHz", 2400000, 2484000, 5, {2408, 2425, 2442, 2459, 2476}, 5, 0, 0},
    /* Mobilfunk-Uplink (Handy sendet): B1 1920-1980 MHz, B7 2500-2570 MHz, je vier
     * Abschnitte. Nur zum Hinschauen und Peilen; der Gerätetest prüft nur 2484-2500 MHz (siehe T_VIEWS). B7 am Gerät
     * geprüft (Handy beim Hochladen, Gegenprobe Flugmodus), B1 noch nicht. B1 liegt wie DECT in der Umweg-Abstimmung: Der Störblock liegt bei
     * 2,2*LO-2281 ... 2,2*LO-2263 MHz, für LO >= 1928 also oberhalb des eigenen Abschnitts. */
    {"LTE B1", 1920000, 1980000, 4, {1928, 1943, 1958, 1973}, 4, 0, 0},
    /* 2,5 GHz: links der Linie 2484-2500 MHz oberhalb des WLAN-Bands (nRF24-Module senden bis
     * 2525 MHz; Anleitungen empfehlen die Kanäle über 2483,5 MHz, um WLAN auszuweichen),
     * rechts LTE B7 2500-2570 MHz. Fünf Abschnitte zu 17,2 MHz, Rand höchstens 8,6 MHz. */
    {"2,5 GHz/B7", 2484000, 2570000, 5, {2493, 2510, 2527, 2544, 2562}, 4, 0, 2500000},
};
#define BAND_COUNT (int)(sizeof(bands) / sizeof(bands[0]))
static bool is_wifi_view(const view_t *v) { return v->lo_khz >= 2400000 && v->hi_khz <= 2500000; }
/* Erste Spalte von Abschnitt i (i = nseg: Bildbreite) */
static int seg_x0(const view_t *v, int i) {
    if (v->split_khz && v->nseg == 2 && i == 1)
        return (int)((int64_t)(v->split_khz - v->lo_khz) * LCD_W / (v->hi_khz - v->lo_khz));
    return i * LCD_W / v->nseg;
}
static int seg_of_col(const view_t *v, int x) {
    int i = 0;
    while (i + 1 < v->nseg && x >= seg_x0(v, i + 1)) i++;
    return i;
}

/* ---------- Joystick ---------- */
#define JOY_UP     39
#define JOY_RIGHT  37
#define JOY_DOWN   38
#define JOY_LEFT   36
#define JOY_CENTER 2
enum { EV_UP = 1, EV_DOWN, EV_LEFT, EV_RIGHT, EV_CENTER, EV_CENTER_LONG };
static QueueHandle_t events;

static void joy_task(void *arg) {
    static const int pins[4] = {JOY_UP, JOY_DOWN, JOY_LEFT, JOY_RIGHT};
    static const uint8_t ev[4] = {EV_UP, EV_DOWN, EV_LEFT, EV_RIGHT};
    int held[4] = {0}, center = 0;
    bool long_sent = false;
    for (;;) {
        for (int j = 0; j < 4; j++) {
            if (gpio_get_level(pins[j])) {
                held[j]++;
                /* Sofort beim Drücken, nach 0,5 s Wiederholung alle 0,15 s */
                if (held[j] == 1 || (held[j] > 25 && (held[j] - 25) % 8 == 0)) xQueueSend(events, &ev[j], 0);
            } else
                held[j] = 0;
        }
        if (gpio_get_level(JOY_CENTER)) {
            center++;
            if (center == 40 && !long_sent) {
                uint8_t e = EV_CENTER_LONG;
                xQueueSend(events, &e, 0);
                long_sent = true;
            }
        } else {
            if (center > 1 && !long_sent) {
                uint8_t e = EV_CENTER;
                xQueueSend(events, &e, 0);
            }
            center = 0;
            long_sent = false;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/* ---------- Spektrum ---------- */
#define NFFT        256
#define CAP_SAMPLES (63 * NFFT) /* knapp unter der Hardwaregrenze von 16380 */
#define BLOCKS      (CAP_SAMPLES / NFFT)
static int16_t fftbuf[2 * NFFT] __attribute__((aligned(16)));
static int16_t win[NFFT];
static uint8_t bitrev[NFFT];
static uint32_t pmax[NFFT];
static uint8_t codes[NFFT]; /* Anzeigereihenfolge links->rechts, 0,5-dB-Schritte */

static void noop(void *ctx) {}

static void dsp_init(void) {
    spectrum_fft_init();
    for (unsigned j = 0; j < NFFT; j++) {
        win[j] = (int16_t)lrintf(16383.5f * (1 - cosf(2 * M_PI * j / NFFT)));
        unsigned r = 0;
        for (unsigned b = 1, k = NFFT >> 1; k; b <<= 1, k >>= 1)
            if (j & b) r |= k;
        bitrev[j] = r;
    }
}

static inline int32_t iq_i(uint32_t w) { return (int32_t)(w << 22) >> 22; }
static inline int32_t iq_q(uint32_t w) { return (int32_t)(w << 12) >> 22; }

static void fft_block(const uint32_t *w, int16_t *fftbuf, uint32_t *pmax) {
    /* Gleichanteil (DC) des Blocks abziehen: Ohne eigene Kalibrierung je Abschnitt bliebe
     * sonst ein Rest, der durch die Fensterung als Hügel um die Abschnittsmitte verschmiert. */
    int32_t si = 0, sq = 0;
    for (unsigned j = 0; j < NFFT; j++) {
        si += iq_i(w[j]);
        sq += iq_q(w[j]);
    }
    int32_t mi = si / (int32_t)NFFT, mq = sq / (int32_t)NFFT;
    for (unsigned j = 0; j < NFFT; j++) {
        int32_t a = ((iq_i(w[j]) - mi) * win[j]) >> 9, b = ((iq_q(w[j]) - mq) * win[j]) >> 9;
        fftbuf[2 * j] = a > 32767 ? 32767 : a < -32768 ? -32768 : a;
        fftbuf[2 * j + 1] = b > 32767 ? 32767 : b < -32768 ? -32768 : b;
    }
    spectrum_fft_poll(fftbuf, NFFT, dsps_fft_w_table_sc16, noop, NULL);
    for (unsigned j = 0; j < NFFT; j++) {
        uint32_t p = spectrum_complex_power(fftbuf[2 * j], fftbuf[2 * j + 1]);
        unsigned bin = bitrev[j];
        if (p > pmax[bin]) pmax[bin] = p;
    }
}

/* ---- FFT auf Kern 0 ----
 * Kern 1 schneidet mit und wählt die Blöcke; ein Task auf Kern 0 rechnet ihre FFTs in ein
 * eigenes Maximum (pmax_w), während Kern 1 schon den nächsten Mitschnitt macht. Am Ende
 * einer Messung wartet Kern 1 auf alle Aufträge und führt beide Maxima zusammen. */
#define DSP_SLOTS 2
static struct {
    uint32_t blk[4][NFFT];
    int n;
} dsp_job[DSP_SLOTS];
static QueueHandle_t dsp_queue, dsp_free;
static uint32_t pmax_w[NFFT];
static int16_t fftbuf_w[2 * NFFT] __attribute__((aligned(16)));

static void dsp_task(void *arg) {
    for (;;) {
        int slot;
        xQueueReceive(dsp_queue, &slot, portMAX_DELAY);
        for (int k = 0; k < dsp_job[slot].n; k++) fft_block(dsp_job[slot].blk[k], fftbuf_w, pmax_w);
        xQueueSend(dsp_free, &slot, portMAX_DELAY);
    }
}

static void dsp_start(void) {
    dsp_queue = xQueueCreate(DSP_SLOTS, sizeof(int));
    dsp_free = xQueueCreate(DSP_SLOTS, sizeof(int));
    for (int i = 0; i < DSP_SLOTS; i++) xQueueSend(dsp_free, &i, 0);
    xTaskCreatePinnedToCore(dsp_task, "dsp", 3072, NULL, 1, NULL, 0);
}

/* Alle Aufträge abwarten (Kern 0 ist dann untätig) und sein Maximum übernehmen */
static void dsp_collect(void) {
    if (!dsp_queue) return;
    int slots[DSP_SLOTS];
    for (int i = 0; i < DSP_SLOTS; i++) xQueueReceive(dsp_free, &slots[i], portMAX_DELAY);
    for (unsigned k = 0; k < NFFT; k++) {
        if (pmax_w[k] > pmax[k]) pmax[k] = pmax_w[k];
        pmax_w[k] = 0;
    }
    for (int i = 0; i < DSP_SLOTS; i++) xQueueSend(dsp_free, &slots[i], 0);
}

/* Eine Aufnahme auswerten: Statt alle 63 Blöcke zu transformieren, nur die drei
 * energiereichsten plus einen zufälligen. So fallen kurze Funkstöße (DECT-Zeitschlitz,
 * WLAN-Paket) sicher auf, ohne dass die Rechenzeit explodiert. */
static uint32_t lfsr = 0xace1u;
static void process_capture(const uint32_t *w) {
    uint32_t energy[BLOCKS];
    for (int b = 0; b < BLOCKS; b++) {
        uint32_t e = 0;
        const uint32_t *p = w + b * NFFT;
        for (unsigned j = 0; j < NFFT; j += 4) {
            int32_t i = iq_i(p[j]), q = iq_q(p[j]);
            e += i * i + q * q;
        }
        energy[b] = e;
    }
    int pick[4] = {-1, -1, -1, -1};
    for (int k = 0; k < 3; k++) {
        uint32_t best = 0;
        for (int b = 0; b < BLOCKS; b++) {
            if (b == pick[0] || b == pick[1]) continue;
            if (pick[k] < 0 || energy[b] > best) {
                best = energy[b];
                pick[k] = b;
            }
        }
    }
    lfsr = (lfsr >> 1) ^ (-(lfsr & 1u) & 0xb400u);
    pick[3] = lfsr % BLOCKS;
    int n = 4;
    if (pick[3] == pick[0] || pick[3] == pick[1] || pick[3] == pick[2]) n = 3;
    /* Kern 0 rechnet die FFTs, wenn ein Auftragsplatz frei ist; sonst rechnet Kern 1 selbst.
     * Die Blöcke werden kopiert, weil der nächste Mitschnitt den Puffer überschreibt. */
    int slot;
    if (dsp_queue && xQueueReceive(dsp_free, &slot, 0) == pdTRUE) {
        for (int k = 0; k < n; k++) memcpy(dsp_job[slot].blk[k], w + pick[k] * NFFT, NFFT * 4);
        dsp_job[slot].n = n;
        xQueueSend(dsp_queue, &slot, portMAX_DELAY);
    } else
        for (int k = 0; k < n; k++) fft_block(w + pick[k] * NFFT, fftbuf, pmax);
}

/* Firmware-Bins -> Anzeige. Wie der Browser-Viewer: Anzeige-Bin k zeigt
 * Firmware-Bin (n/2 - k) mod n, also conj(I+jQ). Mitte (DC) überbrücken. */
static void make_codes(void) {
    for (unsigned k = 0; k < NFFT; k++) codes[k] = spectrum_power_code(pmax[(NFFT / 2 - k) & (NFFT - 1)]);
    unsigned c = NFFT / 2;
    uint8_t m = (codes[c - 2] + codes[c + 2]) / 2;
    codes[c - 1] = codes[c] = codes[c + 1] = m;
}

static uint8_t median_code(void) {
    unsigned hist[256] = {0};
    for (unsigned k = 4; k < NFFT - 4; k++) hist[codes[k]]++;
    unsigned half = (NFFT - 8) / 2, sum = 0;
    for (unsigned v = 0; v < 256; v++) {
        sum += hist[v];
        if (sum > half) return v;
    }
    return 0;
}

/* Misst count Aufnahmen und füllt codes[]. Erwartet gehaltenen Lock. */
/* Messzeiten für die Entwicklerseite (Info, dann runter): je Ansicht gleitende Mittel in µs */
typedef struct { float tune, cap, dsp, draw, total, caps; } prof_t;
static prof_t prof[BAND_COUNT], prof_cur;
static int64_t prof_t0(void) { return esp_timer_get_time(); }
static void prof_fold(int v) {
    prof_t *p = &prof[v];
    const float a = 0.1f;
    p->tune += a * (prof_cur.tune - p->tune);
    p->cap += a * (prof_cur.cap - p->cap);
    p->dsp += a * (prof_cur.dsp - p->dsp);
    p->draw += a * (prof_cur.draw - p->draw);
    p->total += a * (prof_cur.total - p->total);
    p->caps += a * (prof_cur.caps - p->caps);
}

static float lock_wait_us; /* Entwicklerseite: Warten auf das Display je Mitschnitt */
static bool measure(const band_t *b, int count) {
    memset(pmax, 0, sizeof(pmax));
    for (int j = 0; j < count; j++) {
        const uint32_t *w;
        int64_t t = prof_t0();
        lcd_rf_lock(); /* kein SPI-Takt während des Mitschnitts */
        int64_t tl = esp_timer_get_time();
        lock_wait_us += 0.05f * ((float)(tl - t) - lock_wait_us);
        bool ok = oxo_radio_capture(CAP_SAMPLES, b->rate, &w);
        lcd_rf_unlock();
        if (!ok) {
            dsp_collect(); /* offene Aufträge abschließen, Maximum von Kern 0 zurücksetzen */
            return false;
        }
        int64_t t2 = esp_timer_get_time();
        process_capture(w);
        prof_cur.cap += t2 - t;
        prof_cur.dsp += esp_timer_get_time() - t2;
        prof_cur.caps += 1;
    }
    int64_t t = prof_t0();
    dsp_collect();
    make_codes();
    prof_cur.dsp += esp_timer_get_time() - t;
    return true;
}

/* ---------- Spalten: ein Wert je Bildpunktspalte über den Bereich der Ansicht ---------- */
static uint8_t col_code[LCD_W];
static unsigned tuned_mhz; /* 0 = unbekannt */
static int gain;           /* Definition weiter unten */

static int col_khz(const view_t *v, int x) {
    return v->lo_khz + (int)((int64_t)(2 * x + 1) * (v->hi_khz - v->lo_khz) / (2 * LCD_W));
}
static int col_width_khz(const view_t *v) { return (v->hi_khz - v->lo_khz) / LCD_W; }

static void tune_mhz(unsigned mhz) {
    int64_t t = prof_t0();
    if (tuned_mhz != mhz) {
        oxo_radio_tune(mhz);
        tuned_mhz = mhz;
    }
    oxo_radio_gain(gain);
    prof_cur.tune += esp_timer_get_time() - t;
}

/* Misst alle Abschnitte einer Ansicht und füllt col_code[] */
static bool measure_view(const view_t *v) {
    int cw = col_width_khz(v);
    for (int i = 0; i < v->nseg; i++) {
        band_t seg = {v->name, "", v->seg_mhz[i], 1};
        tune_mhz(seg.mhz);
        if (!measure(&seg, v->caps)) return false;
        int x0 = seg_x0(v, i), x1 = seg_x0(v, i + 1);
        for (int x = x0; x < x1; x++) {
            int d = col_khz(v, x) - (int)seg.mhz * 1000;
            int k0 = NFFT / 2 + (d - cw / 2) * NFFT / 40000, k1 = NFFT / 2 + (d + cw / 2) * NFFT / 40000;
            if (k0 < 0) k0 = 0;
            if (k1 > NFFT - 1) k1 = NFFT - 1;
            if (k1 < k0) k1 = k0;
            uint8_t m = 0;
            for (int k = k0; k <= k1; k++)
                if (codes[k] > m) m = codes[k];
            col_code[x] = m;
        }
    }
    return true;
}

static uint8_t median_cols(void) {
    unsigned hist[256] = {0};
    for (int x = 0; x < LCD_W; x++) hist[col_code[x]]++;
    unsigned sum = 0;
    for (unsigned v = 0; v < 256; v++) {
        sum += hist[v];
        if (sum > LCD_W / 2) return v;
    }
    return 0;
}

static int peak_col(void) {
    int best = 2;
    for (int x = 2; x < LCD_W - 2; x++)
        if (col_code[x] > col_code[best]) best = x;
    return best;
}

/* ---------- Bildschirmaufbau ---------- */
/* Große Schrift (13x24) oben und unten */
#define HEAD_H   27
#define SPEC_Y   27
#define SPEC_H   118
#define AXIS_Y   145 /* Strichleiste: alle 10 MHz, alle 50 MHz länger */
#define WF_Y     150
#define WF_H     62
#define FOOT_Y   212

#define C_BG     RGB(0, 0, 0)
#define C_BAR    RGB(24, 32, 56)
#define C_GRID   RGB(40, 40, 48)
#define C_TRACE  RGB(0, 200, 255)
#define C_FILL   RGB(0, 70, 110)
#define C_PEAK   RGB(255, 210, 0)
#define C_TEXT   RGB(230, 230, 230)
#define C_DIM    RGB(140, 140, 150)
#define C_ACCENT RGB(255, 210, 0)

static uint8_t col_trace[LCD_W], col_peak[LCD_W];
static uint8_t waterfall[WF_H][LCD_W];
static int wf_head;
static uint16_t heat[256];
static lcd_text_t texts[24];
static int ntext;

static void text(int x, int y, int scale, uint16_t color, const char *s) {
    if (ntext >= (int)(sizeof(texts) / sizeof(texts[0]))) return;
    lcd_text_t *t = &texts[ntext++];
    t->x = x;
    t->y = y;
    t->scale = scale;
    t->color = color;
    snprintf(t->text, sizeof(t->text), "%s", s);
}
static void text_right(int xr, int y, int scale, uint16_t color, const char *s) {
    text(xr - lcd_text_width(s, scale), y, scale, color, s);
}
static void text_center(int y, int scale, uint16_t color, const char *s) {
    text((LCD_W - lcd_text_width(s, scale)) / 2, y, scale, color, s);
}

static void heat_init(void) {
    /* schwarz -> blau -> türkis -> gelb -> rot -> weiß */
    static const uint8_t stops[][3] = {{0, 0, 0}, {0, 0, 160}, {0, 180, 200}, {255, 220, 0}, {255, 40, 0}, {255, 255, 255}};
    for (int v = 0; v < 256; v++) {
        int seg = v * 5 / 256, f = v * 5 - seg * 256;
        const uint8_t *a = stops[seg], *b = stops[seg + 1];
        heat[v] = RGB(a[0] + (b[0] - a[0]) * f / 256, a[1] + (b[1] - a[1]) * f / 256, a[2] + (b[2] - a[2]) * f / 256);
    }
}

static void fill(uint16_t *row, uint16_t c) {
    for (int x = 0; x < LCD_W; x++) row[x] = c;
}

static int sel; /* gewähltes Band, Definition weiter unten */
enum { MODE_SPECTRUM, MODE_SELECT, MODE_LOCK };
static int mode = MODE_SPECTRUM;
static int mark_x = LCD_W / 2; /* Marker als Bildspalte */
#define C_MARK RGB(255, 0, 255)

/* Ansicht des Bildes, das der Zeichen-Task gerade malt: draw_spectrum setzt sie vor
 * lcd_render_async. sel selbst kann dann schon auf der Bluetooth-Seite stehen
 * (sel == BAND_COUNT, bands[sel] außerhalb der Tabelle). */
static const view_t *rend_view;

static void spectrum_row(uint16_t *row, int y, void *ctx) {
    const view_t *lv = rend_view;
    int line_x = lv->line_khz ? (int)((int64_t)(lv->line_khz - lv->lo_khz) * LCD_W / (lv->hi_khz - lv->lo_khz)) : -1;
    if (y < HEAD_H || y >= FOOT_Y) {
        fill(row, C_BAR);
        return;
    }
    if (y < SPEC_Y + SPEC_H) {
        int h = SPEC_Y + SPEC_H - 1 - y; /* 0 = unten, 1 px = 0,5 dB */
        uint16_t bg = (h % 20 == 0) ? C_GRID : C_BG;
        for (int x = 0; x < LCD_W; x++) {
            uint16_t c = bg;
            if (h < col_trace[x]) c = (h == col_trace[x] - 1) ? C_TRACE : C_FILL;
            if (h == col_peak[x] && col_peak[x] > col_trace[x]) c = C_PEAK;
            row[x] = c;
        }
        if (h % 20 == 0)
            for (int x = LCD_W / 2 - 1; x <= LCD_W / 2; x++) row[x] = C_GRID;
        if (line_x >= 0) row[line_x] = C_DIM; /* Trennlinie, z. B. 2500 MHz */
        if (mode == MODE_SELECT) {
            row[mark_x] = C_MARK;
            if (mark_x + 1 < LCD_W) row[mark_x + 1] = C_MARK;
        }
        return;
    }
    if (y < WF_Y) {
        fill(row, C_BG);
        const view_t *v = lv;
        if (line_x >= 0) row[line_x] = C_DIM;
        int lo = v->lo_khz, span = v->hi_khz - v->lo_khz;
        bool fine = span < 40000; /* schmale Ansicht: Striche alle 2 MHz, lang alle 10 */
        int step = fine ? 2000 : 10000, big = fine ? 10000 : 50000;
        for (int f = (lo / step + 1) * step; f < v->hi_khz; f += step) {
            int x = (int)((int64_t)(f - lo) * LCD_W / span);
            bool major = f % big == 0;
            if (y < AXIS_Y + (major ? 5 : 2)) {
                row[x] = C_DIM; /* grau: weiße Striche sahen wie Signale aus; lang = 10/50 MHz */
                if (major && x + 1 < LCD_W) row[x + 1] = C_DIM;
            }
        }
        return;
    }
    const uint8_t *line = waterfall[(wf_head + (y - WF_Y)) % WF_H];
    for (int x = 0; x < LCD_W; x++) row[x] = heat[line[x]];
    if (line_x >= 0 && (y & 1)) row[line_x] = C_DIM; /* gestrichelt: keine Verwechslung mit einem Sender */
    if (mode == MODE_SELECT && (y & 3) == 0) row[mark_x] = C_MARK;
}

static void text_row_bg(uint16_t *row, int y, void *ctx) {
    fill(row, (y < HEAD_H || y >= FOOT_Y) ? C_BAR : C_BG);
}

/* ---------- Zustand ---------- */
enum { VIEW_SPECTRUM, VIEW_OVERVIEW };
static int view = VIEW_SPECTRUM, sel = 0;
static int gain = 40;
static int floor_code = -1;
static unsigned frame_count;
static uint8_t hold[LCD_W];
typedef struct {
    bool valid;
    int excess_half_db; /* Abstand Spitze über Rauschen in 0,5-dB-Schritten */
    int peak_khz;
} overview_t;
static overview_t ov[BAND_COUNT];
static int ov_next;

/* Anzeigename einer Ansicht: Dezimalzeichen je Sprache */
static const char *vname(const view_t *v) {
    if (oxo_lang == L_EN && !strcmp(v->name, "2,4 GHz")) return "2.4 GHz";
    if (oxo_lang == L_EN && !strcmp(v->name, "2,5 GHz/B7")) return "2.5 GHz/B7";
    if (oxo_lang == L_EN && !strcmp(v->name, "2,5 GHz")) return "2.5 GHz"; /* Gerätetest */
    return v->name;
}

/* Sprache im Flash merken (NVS), damit sie den Neustart übersteht */
static void lang_load(void) {
    nvs_handle_t h;
    uint8_t l;
    if (nvs_open("petze", NVS_READONLY, &h) != ESP_OK) return;
    if (nvs_get_u8(h, "lang", &l) == ESP_OK && l < LANGS) oxo_lang = l;
    nvs_close(h);
}
static void lang_save(void) {
    nvs_handle_t h;
    if (nvs_open("petze", NVS_READWRITE, &h) != ESP_OK) return;
    nvs_set_u8(h, "lang", oxo_lang);
    nvs_commit(h);
    nvs_close(h);
}

static void fmt_mhz(char *out, size_t n, int khz) {
    snprintf(out, n, oxo_lang == L_EN ? "%d.%d MHz" : "%d,%d MHz", khz / 1000, (khz % 1000) / 100);
}

/* Pegel um eine Spalte: Maximum über ±0,6 MHz */
static int level_col(int x) {
    int w = 600 / col_width_khz(&bands[sel]), m = 0;
    if (w < 1) w = 1;
    for (int j = x - w; j <= x + w; j++)
        if (j >= 0 && j < LCD_W && col_code[j] > m) m = col_code[j];
    return m;
}

/* Pegel um ein Bin (Peil-Abstimmung): Maximum über ±w Bins */
static int level_at_w(int k, int w) {
    int m = 0;
    for (int j = k - w; j <= k + w; j++)
        if (j >= 0 && j < NFFT && codes[j] > m) m = codes[j];
    return m;
}

/* Nächste Spitze links (dir < 0) oder rechts (dir > 0) vom Marker. Spitze = höchster
 * Punkt in ±1 MHz, mindestens 6 dB über dem Rauschen und mindestens 6 dB über dem
 * tiefsten Punkt in ±2 MHz. So springt der Marker über die Zacken einer breiten
 * WLAN-Beule hinweg zu deutlich abgesetzten Spitzen. Keine gefunden: Marker bleibt. */
/* Kanäle zum Ansteuern im Auswahlmodus (hoch/runter): DECT 0-9 (1897,344 MHz abwärts in
 * 1,728-MHz-Schritten), WLAN 1-13 (2412 MHz + 5 MHz je Kanal) */
static int mark_chan = -1, mark_chan_khz; /* -1: Markierung steht nicht auf einem Kanal */
static int chan_khz(const view_t *v, int n) {
    return is_wifi_view(v) ? 2412000 + 5000 * (n - 1) : 1897344 - 1728 * n;
}
static void chan_step(int dir) { /* dir +1 = nächster Kanal zu höheren Frequenzen */
    const view_t *v = &bands[sel];
    int first = is_wifi_view(v) ? 1 : 0, last = is_wifi_view(v) ? 13 : 9;
    int cur = mark_chan >= 0 ? mark_chan_khz : col_khz(v, mark_x), best = -1, best_khz = 0;
    for (int n = first; n <= last; n++) {
        int f = chan_khz(v, n);
        if (f < v->lo_khz || f >= v->hi_khz) continue;
        if (dir > 0 ? f > cur + 1 : f < cur - 1)
            if (best < 0 || (dir > 0 ? f < best_khz : f > best_khz)) best = n, best_khz = f;
    }
    if (best < 0) { /* kein Kanal mehr in dieser Richtung (z. B. 2484-2500 MHz, LTE): frei weiter */
        int step = is_wifi_view(v) ? 5000 : 1000, cw = col_width_khz(v);
        int f = cur + dir * step;
        if (f < v->lo_khz) f = v->lo_khz;
        if (f > v->hi_khz - cw) f = v->hi_khz - cw;
        int x = (int)((int64_t)(f - v->lo_khz) * LCD_W / (v->hi_khz - v->lo_khz));
        if (x == mark_x && mark_chan < 0) return;
        mark_chan = -1;
        mark_x = x;
        return;
    }
    mark_chan = best;
    mark_chan_khz = best_khz;
    mark_x = (int)((int64_t)(best_khz - v->lo_khz) * LCD_W / (v->hi_khz - v->lo_khz));
}

/* 2,4 GHz, Auswahlmodus: Name des stärksten WLANs auf dem Kanal an der Markierung. Beim
 * Betreten des Auswahlmodus scannt die Petze jedes Mal einmal alle Kanäle (~2 s, das
 * Spektrum steht so lange); Namen älter als 5 min werden nicht mehr gezeigt. */
#define WIFI_NAMES_MAX_AGE 300000000LL
static bool wifi_names_pending, wifi_names_scanning;
/* Laufschrift: schreibt nach out den Ausschnitt von s, der in fit Zeichen passt. Passt s ganz,
 * kommt es unverändert zurück (Rückgabe false). Sonst 1,5 s stehen, alle 0,25 s ein Zeichen
 * weiter, am Ende 1,5 s stehen, von vorn; t0 = Beginn (beim Anwählen setzen). Zählt Zeichen,
 * nicht Bytes (UTF-8). out mindestens 40 Byte wie lcd_text_t.text. */
static bool marquee(char *out, size_t n, const char *s, int fit, int64_t t0) {
    int len = 0;
    for (const char *q = s; *q; q++) len += ((uint8_t)*q & 0xC0) != 0x80;
    if (len <= fit || fit < 1) {
        snprintf(out, n, "%s", s);
        return false;
    }
    int steps = len - fit, ms = (int)((esp_timer_get_time() - t0) / 1000) % (3000 + steps * 250);
    int off = ms < 1500 ? 0 : ms < 1500 + steps * 250 ? (ms - 1500) / 250 : steps;
    for (int k = 0; k < off && *s; k++)
        do s++; while (((uint8_t)*s & 0xC0) == 0x80);
    int b = 0;
    for (int k = 0; k < fit && s[b] && b < (int)n - 5; k++)
        do out[b] = s[b], b++; while (((uint8_t)s[b] & 0xC0) == 0x80);
    out[b] = 0;
    return true;
}

/* Stärkstes WLAN auf dem Kanal bei f (kHz) aus dem letzten Scan; Rückgabe: Anzahl Netze */
static int wifi_best_at(int f, wifi_net_t *best) {
    if (f < 2400000 || f > 2484000) return 0; /* außerhalb des WLAN-Bands: kein Netz */
    int ch = (f - 2412000 + 2500) / 5000 + 1; /* nächstgelegener Kanal */
    if (ch < 1) ch = 1;
    if (ch > 13) ch = 13;
    return wifi_channel_info(ch, WIFI_NAMES_MAX_AGE, best);
}

static void wifi_names_label(char *out, size_t n) {
    out[0] = 0;
    const view_t *v = &bands[sel];
    if (!is_wifi_view(v)) return;
    wifi_net_t best;
    int cnt = wifi_best_at(mark_chan >= 0 ? mark_chan_khz : col_khz(v, mark_x), &best);
    if (!cnt) return;
    char name[34];
    snprintf(name, sizeof(name), "%s", best.ssid[0] ? best.ssid : TR(S_HIDDEN));
    if (cnt > 1) snprintf(out, n, "%.20s +%d", name, cnt - 1);
    else snprintf(out, n, "%.24s", name);
    for (int l = strlen(out); l > 0 && lcd_text_width(out, 2) > LCD_W - 8; l--) out[l - 1] = 0;
}

static int next_peak(int from, int dir) {
    int cw = col_width_khz(&bands[sel]), n1 = 1000 / cw, n2 = 2000 / cw;
    if (n1 < 2) n1 = 2;
    if (n2 < 4) n2 = 4;
    for (int x = from + dir * n1; x >= 2 && x < LCD_W - 2; x += dir) {
        int c = col_code[x];
        if (c - floor_code < 12) continue;
        bool top = true;
        int lo = 255;
        for (int j = x - n2; j <= x + n2; j++) {
            if (j < 0 || j >= LCD_W) continue;
            if (j >= x - n1 && j <= x + n1 && j != x && (col_code[j] > c || (col_code[j] == c && j < x))) top = false;
            if (col_code[j] < lo) lo = col_code[j];
        }
        if (top && c - lo >= 12) return x;
    }
    return from;
}

static void draw_spectrum(void) {
    lcd_wait(); /* voriges Bild fertig, bevor Spur und Wasserfall weiterrücken */
    const view_t *b = &bands[sel];
    uint8_t f = median_cols();
    frame_count++;
    floor_code = floor_code < 0 ? f : (floor_code * 7 + f + 4) / 8;
    int bottom = floor_code - 10;
    for (int x = 0; x < LCD_W; x++) {
        uint8_t m = col_code[x];
        int h = m - bottom;
        h = h < 0 ? 0 : h > SPEC_H ? SPEC_H : h;
        col_trace[x] = h;
        if (hold[x] > h && (frame_count & 3) == 0) hold[x]--; /* langsam abklingen */
        if (h > hold[x]) hold[x] = h;
        col_peak[x] = hold[x];
        int v = (m - floor_code) * 6;
        waterfall[wf_head][x] = v < 0 ? 0 : v > 255 ? 255 : v;
    }
    /* neueste Zeile oben: Kopf eins zurück */
    wf_head = (wf_head + WF_H - 1) % WF_H;

    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, vname(b));
    snprintf(s, sizeof(s), TR(S_GAIN), gain);
    text_right(LCD_W - 4, 2, 2, C_TEXT, s);
    int pk = peak_col();
    int excess = (col_code[pk] - floor_code) / 2;
    if (mode == MODE_SELECT) {
        if (lcd_text_width(vname(b), 2) < 100) text(4 + lcd_text_width(vname(b), 2) + 12, 2, 2, C_MARK, TR(S_SELECT_TAG));
        if (mark_chan >= 0) { /* auf einem Kanal: Nummer und genaue Mittenfrequenz */
            int f = mark_chan_khz;
            snprintf(s, sizeof(s), oxo_lang == L_EN ? "%s%d %d.%d" : "%s%d %d,%d", TR(S_CH_SHORT), mark_chan,
                     f / 1000, (f % 1000) / 100);
        } else
            fmt_mhz(s, sizeof(s), col_khz(b, mark_x));
        text(4, FOOT_Y + 2, 2, C_MARK, s);
        snprintf(s, sizeof(s), "%+d", (level_col(mark_x) - floor_code) / 2);
        text_right(LCD_W - 4, FOOT_Y + 2, 2, C_MARK, s);
        if (wifi_names_scanning)
            text_center(SPEC_Y + 4, 2, C_TEXT, TR(S_WIFI_SCAN));
        else {
            wifi_names_label(s, sizeof(s));
            if (s[0]) text_center(SPEC_Y + 4, 2, C_MARK, s);
        }
    } else {
        /* Fußzeile lesbar halten: höchstens alle 0,5 s neu, dazwischen die stärkste Spitze
         * merken; „ruhig“ erst, wenn 2 s lang nichts über der Schwelle lag. */
        static int64_t foot_next, foot_seen;
        static int foot_khz, foot_db = -1, best_khz, best_db = -1, foot_sel = -1;
        int64_t now = esp_timer_get_time();
        if (foot_sel != sel) { /* andere Ansicht: alte Anzeige verwerfen */
            foot_sel = sel;
            foot_db = best_db = -1;
            foot_seen = foot_next = 0;
        }
        if (excess >= 6 && excess > best_db) {
            best_db = excess;
            best_khz = col_khz(b, pk);
        }
        if (now >= foot_next) {
            if (best_db >= 0) {
                foot_db = best_db;
                foot_khz = best_khz;
                foot_seen = now;
            } else if (now - foot_seen > 2000000)
                foot_db = -1;
            best_db = -1;
            foot_next = now + 500000;
        }
        if (foot_db >= 0) {
            fmt_mhz(s, sizeof(s), foot_khz);
            text(4, FOOT_Y + 2, 2, C_TEXT, s);
            snprintf(s, sizeof(s), "+%d", foot_db);
            text_right(LCD_W - 4, FOOT_Y + 2, 2, foot_db >= 15 ? RGB(255, 80, 60) : C_ACCENT, s);
        } else
            text(4, FOOT_Y + 2, 2, C_DIM, TR(S_QUIET));
    }
    rend_view = b;
    lcd_render_async(spectrum_row, NULL, texts, ntext); /* zeichnet auf Kern 0, Messung läuft weiter */
}

#define OV_Y 32
#define OV_H ((LCD_H - OV_Y) / BAND_COUNT)
/* ---------- Peilen ---------- */
static int lock_show = 0, lock_max = 0; /* angezeigter Wert und Höchstwert in 0,5 dB */
static int lock_khz;          /* Peilfrequenz */
static unsigned lock_tune;    /* 0 = wie Band, sonst eigene Abstimmung (MHz) */
static int lock_k;            /* Bin der Peilfrequenz in der Peil-Abstimmung */
static band_t lock_band;      /* Band für die Peil-Abstimmung (40 MS/s) */
static char lock_info[64];    /* 2,4 GHz: stärkstes Netz auf dem Kanal und Hersteller, sonst leer */
static int64_t lock_info_t0;  /* Beginn des Laufschrift-Zyklus */

static void lock_start(void) {
    const view_t *v = &bands[sel];
    lock_khz = mark_chan >= 0 ? mark_chan_khz : col_khz(v, mark_x);
    lock_show = lock_max = 0;
    floor_code = -1;
    if (is_wifi_view(v)) { /* 2,4 GHz: Peilfrequenz 4 MHz neben die Mitte holen */
        lock_tune = (unsigned)((lock_khz - 4000 + 500) / 1000);
    } else { /* DECT: Abstimmung des Abschnitts, in dem die Peilfrequenz liegt */
        lock_tune = v->seg_mhz[seg_of_col(v, mark_x)];
    }
    lock_band = (band_t){v->name, "", lock_tune, 1};
    lock_k = NFFT / 2 + (lock_khz - (int)lock_tune * 1000) * NFFT / 40000;
    /* Was der letzte WLAN-Scan auf diesem Kanal kennt: das stärkste Netz (wie im Auswahlmodus)
     * und sein Hersteller. Die Peilung selbst misst weiter alles, was dort funkt. */
    lock_info[0] = 0;
    wifi_net_t best;
    int cnt = is_wifi_view(v) ? wifi_best_at(lock_khz, &best) : 0;
    if (cnt) {
        /* Große Schrift; was nicht in die Zeile passt, läuft (draw_lock) */
        const char *mk = oui_vendor(best.bssid);
        char more[16] = "";
        if (cnt > 1) snprintf(more, sizeof(more), " +%d", cnt - 1);
        snprintf(lock_info, sizeof(lock_info), "%.32s%s%s%s", best.ssid[0] ? best.ssid : TR(S_HIDDEN), more,
                 mk ? " " : "", mk ? mk : "");
        lock_info_t0 = esp_timer_get_time();
    }
}
#define LOCK_BAR_Y (lock_info[0] ? 134 : 120) /* mit Netzzeile tiefer */
#define LOCK_BAR_H 44
#define LOCK_FULL_DB 50

static uint16_t level_color(int db) {
    return db >= 25 ? RGB(255, 60, 40) : db >= 12 ? RGB(255, 200, 0) : RGB(0, 200, 120);
}

static void lock_row(uint16_t *row, int y, void *ctx) {
    fill(row, y < HEAD_H || y >= FOOT_Y ? C_BAR : C_BG);
    if (y >= LOCK_BAR_Y && y < LOCK_BAR_Y + LOCK_BAR_H) {
        int db = lock_show / 2, w = db <= 0 ? 0 : db * (LCD_W - 12) / LOCK_FULL_DB;
        if (w > LCD_W - 12) w = LCD_W - 12;
        for (int x = 6; x < 6 + w; x++) row[x] = level_color(db);
        int mx = 6 + (lock_max / 2) * (LCD_W - 12) / LOCK_FULL_DB; /* Höchstwert-Strich */
        if (lock_max > 0 && mx < LCD_W - 6) row[mx] = row[mx + 1] = C_TEXT;
        for (int t = 0; t <= LOCK_FULL_DB; t += 10) { /* Skala alle 10 dB */
            int tx = 6 + t * (LCD_W - 12) / LOCK_FULL_DB;
            if (y >= LOCK_BAR_Y + LOCK_BAR_H - 6 && tx < LCD_W) row[tx] = C_DIM;
        }
    }
}

static void draw_lock(void) {
    lcd_wait();
    uint8_t f = median_code();
    floor_code = floor_code < 0 ? f : (floor_code * 7 + f + 4) / 8;
    /* ±0,6 MHz um die Peilfrequenz (bei 40 MS/s sind das ±4 Bins) */
    int lv = level_at_w(lock_k, is_wifi_view(&bands[sel]) ? 4 : 2) - floor_code;
    if (lv < 0) lv = 0;
    /* Sofort hoch, langsam runter (0,5 dB je Bild): kurze Funkstöße bleiben sichtbar */
    lock_show = lv > lock_show ? lv : lock_show > 0 ? lock_show - 1 : 0;
    if (lock_show > lock_max) lock_max = lock_show;
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, TR(S_LOCATE));
    snprintf(s, sizeof(s), TR(S_GAIN), gain);
    text_right(LCD_W - 4, 2, 2, C_TEXT, s);
    fmt_mhz(s, sizeof(s), lock_khz);
    text_center(lock_info[0] ? 30 : 40, 2, C_MARK, s);
    if (lock_info[0]) { /* Netz auf dem Kanal und Hersteller; zu lang: Laufschrift */
        char w[40];
        if (marquee(w, sizeof(w), lock_info, (LCD_W - 8) / lcd_text_width("M", 2), lock_info_t0))
            text(4, 56, 2, C_TEXT, w);
        else
            text_center(56, 2, C_TEXT, w);
    }
    snprintf(s, sizeof(s), "%+d dB", lock_show / 2);
    text_center(lock_info[0] ? 82 : 70, 3, level_color(lock_show / 2), s);
    snprintf(s, sizeof(s), "max %+d", lock_max / 2);
    text_center(lock_info[0] ? 184 : 175, 2, C_DIM, s);
    text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BACK));
    lcd_render_async(lock_row, NULL, texts, ntext);
}

static void overview_row(uint16_t *row, int y, void *ctx) {
    fill(row, y < HEAD_H ? C_BAR : C_BG);
    if (y < OV_Y) return;
    int i = (y - OV_Y) / OV_H, r = (y - OV_Y) % OV_H;
    if (i < 0 || i >= BAND_COUNT) return;
    if (i == sel && (r == 0 || r == OV_H - 4))
        for (int x = 2; x < LCD_W - 2; x++) row[x] = C_DIM;
    if (r >= 62 && r < 80 && ov[i].valid) {
        int db = ov[i].excess_half_db / 2;
        int w = db <= 0 ? 0 : db * 5;
        if (w > LCD_W - 12) w = LCD_W - 12;
        uint16_t c = db >= 15 ? RGB(255, 60, 40) : db >= 6 ? RGB(255, 200, 0) : RGB(90, 90, 100);
        for (int x = 6; x < 6 + w; x++) row[x] = c;
    }
}

static void draw_overview(void) {
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, TR(S_OVERVIEW));
    snprintf(s, sizeof(s), TR(S_GAIN), gain);
    text_right(LCD_W - 4, 2, 2, C_TEXT, s);
    for (int i = 0; i < BAND_COUNT; i++) {
        int y = OV_Y + i * OV_H;
        text(6, y + 6, 2, i == sel ? C_ACCENT : C_TEXT, vname(&bands[i]));
        if (ov[i].valid) {
            int db = ov[i].excess_half_db / 2;
            if (db >= 6) {
                snprintf(s, sizeof(s), "+%d dB", db);
                text_right(LCD_W - 6, y + 6, 2, db >= 15 ? RGB(255, 80, 60) : C_ACCENT, s);
                fmt_mhz(s, sizeof(s), ov[i].peak_khz);
                text(6, y + 34, 2, C_TEXT, s);
            } else
                text_right(LCD_W - 6, y + 6, 2, C_DIM, TR(S_QUIET));
        }
    }
    lcd_render(overview_row, NULL, texts, ntext);
}

static void overview_step(void) {
    int i = ov_next;
    ov_next = (ov_next + 1) % BAND_COUNT;
    int saved = sel;
    sel = i; /* measure_view/col_khz arbeiten mit der Ansicht i */
    bool ok = measure_view(&bands[i]);
    sel = saved;
    if (!ok) return;
    int f = median_cols();
    int pk = peak_col();
    ov[i].valid = true;
    ov[i].excess_half_db = col_code[pk] - f;
    ov[i].peak_khz = col_khz(&bands[i], pk);
}

static void draw_host(void) {
    ntext = 0;
    text(4, 2, 2, C_ACCENT, TR(S_PC_TITLE));
    text_center(80, 2, C_TEXT, TR(S_PC_1));
    text_center(108, 2, C_TEXT, TR(S_PC_2));
    text_center(160, 2, C_DIM, TR(S_PC_3));
    text_center(188, 2, C_DIM, TR(S_PC_4));
    lcd_render(text_row_bg, NULL, texts, ntext);
}

/* Startseite: Name, Version und ein Steuerkreuz als Bedienhilfe. Liegt im Seitenkreis
 * zwischen Gerätetest und DECT. Farben: links/rechts gelb (blättern), hoch/runter blau
 * (Sprache), Mitte grün (Info); die Erklärungen rechts daneben in denselben Farben. */
#define PAD_X 56  /* Mitte des Steuerkreuzes */
#define PAD_Y 150
#define PAD_ARM 46 /* Armlänge ab Mitte */
#define PAD_W 15   /* halbe Armbreite */
#define C_PAD     RGB(55, 55, 70)
#define C_PAD_LR  C_ACCENT
#define C_PAD_UD  RGB(90, 160, 255)
#define C_PAD_MID RGB(0, 200, 120)

static void home_row(uint16_t *row, int y, void *ctx) {
    fill(row, C_BG);
    int dy = y - PAD_Y;
    for (int x = PAD_X - PAD_ARM; x <= PAD_X + PAD_ARM; x++) { /* Kreuz */
        int dx = x - PAD_X;
        bool arm = (abs(dx) <= PAD_W && abs(dy) <= PAD_ARM) || (abs(dy) <= PAD_W && abs(dx) <= PAD_ARM);
        if (!arm) continue;
        uint16_t c = C_PAD;
        int ady = abs(dy), adx = abs(dx);
        /* Dreiecke in den Armen: Spitze außen, 20 px lang, halbe Breite bis 11 px */
        if (ady >= 20 && ady <= 40 && adx <= (40 - ady) * 11 / 20) c = C_PAD_UD;
        if (adx >= 20 && adx <= 40 && ady <= (40 - adx) * 11 / 20) c = C_PAD_LR;
        if (adx <= 7 && ady <= 7) c = C_PAD_MID; /* Mitte */
        row[x] = c;
    }
}

/* Startbild beim Einschalten: Maskottchen aus splash.h (RGB565, lauflängenkodiert).
 * lcd_render liefert die Zeilen der Reihe nach, der Dekoder läuft einfach weiter. */
static void splash_img_row(uint16_t *row, int y, void *ctx) {
    static size_t pos;
    static int left;
    static uint16_t color;
    if (y == 0) pos = 0, left = 0;
    for (int x = 0; x < LCD_W; x++) {
        if (!left && pos + 2 < sizeof(splash_rle)) {
            left = splash_rle[pos];
            color = (uint16_t)(splash_rle[pos + 1] | splash_rle[pos + 2] << 8);
            pos += 3;
        }
        row[x] = color;
        if (left) left--;
    }
}

static bool home_info; /* Mitte auf der Startseite: Autor, Projektseite, freier Speicher */
static int home_diag; /* Info, dann runter: Messzeiten für die Entwicklung (1), noch mal runter: Mitschnitt in µs (2) */

static void draw_capdiag(void) {
    /* Ein Mitschnitt in Schritten, µs (gleitendes Mittel über beide Ansichten) */
    ntext = 0;
    char s[24];
    text(4, 2, 2, C_ACCENT, "Capture us");
    static const char *lbl[] = {"wait", "check", "fill", "filter", "setup", "dump", "restore", "verify"};
    float sum = 0;
    for (int r = 0; r < 8; r++) {
        float v = r == 0 ? lock_wait_us : oxo_cap_us[r - 1];
        sum += v;
        int y = 32 + r * 22;
        text(4, y, 2, r == 5 ? C_ACCENT : C_TEXT, lbl[r]);
        snprintf(s, sizeof(s), "%.0f", v);
        text_right(236, y, 2, r == 5 ? C_ACCENT : C_TEXT, s);
    }
    text(4, FOOT_Y + 2, 2, C_PAD_MID, "sum");
    snprintf(s, sizeof(s), "%.0f", sum);
    text_right(236, FOOT_Y + 2, 2, C_PAD_MID, s);
    lcd_render(text_row_bg, NULL, texts, ntext);
}

static void draw_diag(void) {
    ntext = 0;
    char s[24];
    text(4, 2, 2, C_ACCENT, "Timing ms");
    text_right(166, 32, 2, C_DIM, "DECT");
    text_right(236, 32, 2, C_DIM, "2.4");
    static const char *lbl[] = {"tune", "capture", "dsp", "draw", "total"};
    for (int r = 0; r < 5; r++) {
        int y = 58 + r * 24;
        text(4, y, 2, r == 4 ? C_ACCENT : C_TEXT, lbl[r]);
        for (int b = 0; b < BAND_COUNT; b++) {
            const prof_t *p = &prof[b];
            float v = (r == 0 ? p->tune : r == 1 ? p->cap : r == 2 ? p->dsp : r == 3 ? p->draw : p->total) / 1000;
            snprintf(s, sizeof(s), "%.0f", v);
            text_right(b ? 236 : 166, y, 2, r == 4 ? C_ACCENT : C_TEXT, s);
        }
    }
    /* Anteil echten Zuhörens: Mitschnitte x 409,5 µs / Gesamtzeit */
    text(4, 182, 2, C_PAD_MID, "listen");
    for (int b = 0; b < BAND_COUNT; b++) {
        float l = prof[b].total > 0 ? 100 * prof[b].caps * (CAP_SAMPLES / 40.0f) / prof[b].total : 0;
        snprintf(s, sizeof(s), "%.1f%%", l);
        text_right(b ? 236 : 166, 182, 2, C_PAD_MID, s);
    }
    text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BACK));
    lcd_render(text_row_bg, NULL, texts, ntext);
}

static void draw_home(void) {
    ntext = 0;
    if (home_diag) {
        if (home_diag == 2) draw_capdiag();
        else draw_diag();
        return;
    }
    if (home_info) {
        char s[40];
        text(4, 2, 2, C_ACCENT, "Funkpetze 1.3");
        text_center(32, 2, C_TEXT, "Nikolai Radke");
        text_center(60, 2, C_DIM, "github.com/");
        text_center(84, 2, C_DIM, "NikolaiRadke/");
        text_center(108, 2, C_DIM, "Funkpetze");
        text_center(136, 2, C_TEXT, TR(S_USES_SDR));
        /* Freier Speicher: internes RAM und PSRAM getrennt */
        snprintf(s, sizeof(s), TR(S_RAM_FREE), (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024));
        text_center(162, 2, C_TEXT, s);
        size_t ps = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);
        if (ps)
        {
            unsigned kb = (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024);
            snprintf(s, sizeof(s), TR(S_PSRAM_FREE), kb / 1024, (kb % 1024) * 10 / 1024);
        }
        else
            snprintf(s, sizeof(s), "%s", TR(S_NO_PSRAM));
        text_center(186, 2, C_TEXT, s);
        text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BACK));
        lcd_render(text_row_bg, NULL, texts, ntext);
        return;
    }
    text_center(22, 2, C_ACCENT, "Funkpetze");
    text_center(54, 2, C_TEXT, "Version 1.3");
    text(112, 100, 2, C_PAD_UD, TR(S_LANG_LABEL));
    text(112, 124, 2, C_PAD_UD, TR(S_LANG_NAME));
    text(112, 160, 2, C_PAD_LR, TR(S_BROWSE));
    text(112, 192, 2, C_PAD_MID, TR(S_INFO));
    lcd_render(home_row, NULL, texts, ntext);
}

#define PAGE_BLE  BAND_COUNT
#define PAGE_WIFI (BAND_COUNT + 1)
#define PAGE_TEST (BAND_COUNT + 2)
#define PAGE_HOME (BAND_COUNT + 3) /* rechts davon kommt wieder DECT */
#define PAGES     (BAND_COUNT + 4)

/* ---------- Bluetooth-Seite ----------
 * Liste: Mitte kurz = Auswahl (hoch/runter), Mitte kurz = Peilen, Mitte = zurück. */
enum { BLE_LIST, BLE_SELECT, BLE_LOCK };
static ble_dev_t ble_list[40];
static int ble_n, ble_first, ble_mode = BLE_LIST;
static int64_t ble_drawn;
static uint8_t ble_addr[6];   /* ausgewähltes Gerät */
/* Laufschrift für die angewählte Zeile: Beginn neu, sobald eine andere Zeile gewählt ist */
static int64_t sel_t0;
static uint8_t sel_key[6];
static int64_t sel_start(const uint8_t key[6]) {
    if (memcmp(sel_key, key, 6)) {
        memcpy(sel_key, key, 6);
        sel_t0 = esp_timer_get_time();
    }
    return sel_t0;
}
static int ble_lock_max;      /* Höchstwert beim Peilen, dBm */
static char ble_lock_label[18];
static uint8_t ble_lock_alarm;
static uint8_t ble_lock_cat;
#define BLE_ROWS 6
#define BLE_ROW_Y(i) (32 + (i) * 30)

static uint16_t alarm_color(uint8_t alarm, bool labeled) {
    return alarm == 2 ? RGB(255, 60, 40) : alarm == 1 ? RGB(255, 200, 0) : labeled ? C_TEXT : C_DIM;
}

static const char *cat_name(uint8_t cat) { /* NULL = unbekannt */
    return cat == BLE_CAT_TRACKER ? TR(S_CAT_TRACKER) : cat == BLE_CAT_SENSOR ? TR(S_CAT_SENSOR)
         : cat == BLE_CAT_BEACON  ? TR(S_CAT_BEACON)  : NULL;
}

/* Wie lange ein Tracker schon ohne Unterbrechung zu hören ist; false = nicht anzeigen */
static bool tracker_since(const ble_dev_t *d, char *out, size_t n) {
    if (!d->since_ms || !(d->alarm || d->cat == BLE_CAT_TRACKER)) return false;
    uint32_t m = (d->seen_ms - d->since_ms) / 60000;
    if (m < 1) snprintf(out, n, "<1 min");
    else if (m < 100) snprintf(out, n, "%u min", (unsigned)m);
    else snprintf(out, n, "%u h", (unsigned)(m / 60));
    return true;
}

static int ble_index(void) { /* Position des ausgewählten Geräts in der Liste, -1 = nicht da */
    for (int i = 0; i < ble_n; i++)
        if (!memcmp(ble_list[i].addr, ble_addr, 6)) return i;
    return -1;
}

typedef struct { int min_dbm; int name; uint16_t color; } stage_t; /* name: Text-Kennung */
static const stage_t stages[] = { /* grobe Erfahrungswerte, hängen von der Sendeleistung ab */
    {-48, S_ST_HERE, RGB(255, 40, 40)},
    {-60, S_ST_VNEAR, RGB(255, 130, 0)},
    {-70, S_ST_NEAR, RGB(255, 210, 0)},
    {-85, S_ST_MID, RGB(0, 200, 120)}, /* nicht "im Raum": Wände dämpfen, Nachbarn sind auch hier */
    {-127, S_ST_FAR, RGB(90, 140, 255)},
};
static const stage_t *stage_of(int dbm) {
    for (unsigned i = 0; i < sizeof(stages) / sizeof(stages[0]) - 1; i++)
        if (dbm >= stages[i].min_dbm) return &stages[i];
    return &stages[sizeof(stages) / sizeof(stages[0]) - 1];
}

#define NSTAGES (int)(sizeof(stages) / sizeof(stages[0]))
static int8_t ble_row_bars[BLE_ROWS]; /* Balken je Zeile: 1 = fern ... NSTAGES = hier */
static bool ble_row_stale[BLE_ROWS]; /* Gerät schweigt seit einigen Sekunden: grau */
#define BLE_STALE_MS 5000
static bool ble_stale(const ble_dev_t *d) { return ble_now_ms() - d->seen_ms > BLE_STALE_MS; }

#define BLE_LIST_Y0 BLE_ROW_Y(0) - 2
#define BLE_LIST_Y1 BLE_ROW_Y(BLE_ROWS) - 3

static void ble_row(uint16_t *row, int y, void *ctx) {
    text_row_bg(row, y, ctx);
    int i = ble_index() - ble_first;
    if (ble_mode == BLE_SELECT && i >= 0 && i < BLE_ROWS && y >= BLE_ROW_Y(i) - 2 && y < BLE_ROW_Y(i) + 27)
        fill(row, RGB(40, 50, 110));
    /* Signalbalken wie beim Handy statt dBm-Zahl, in der Farbe der Entfernungsstufe */
    for (int r = 0; r < BLE_ROWS; r++) {
        int y0 = BLE_ROW_Y(r) + 23, n = ble_row_bars[r];
        if (n <= 0 || y > y0 || y < y0 - 21) continue;
        uint16_t c = ble_row_stale[r] ? RGB(80, 80, 90) : stages[NSTAGES - n].color;
        for (int b = 0; b < NSTAGES; b++) {
            int h = 4 + b * 5;
            if (y <= y0 - h) continue;
            for (int x = 6 + b * 11; x < 6 + b * 11 + 8; x++) row[x] = b < n ? c : C_GRID;
        }
    }
    /* Rollbalken rechts, wenn die Liste länger ist als der Schirm */
    if (ble_n > BLE_ROWS && y >= BLE_LIST_Y0 && y < BLE_LIST_Y1) {
        int h = BLE_LIST_Y1 - BLE_LIST_Y0;
        int t0 = BLE_LIST_Y0 + ble_first * h / ble_n, t1 = BLE_LIST_Y0 + (ble_first + BLE_ROWS) * h / ble_n;
        uint16_t c = y >= t0 && y < t1 ? C_TEXT : C_GRID;
        for (int x = LCD_W - 5; x < LCD_W - 1; x++) row[x] = c;
    }
}

static void draw_ble(void) {
    if (ble_mode == BLE_SELECT) {
        /* Beim Auswählen bleibt die Reihenfolge stehen, nur die Werte werden aufgefrischt */
        for (int i = 0; i < ble_n; i++) {
            ble_dev_t d;
            if (ble_get(ble_list[i].addr, &d)) ble_list[i] = d;
        }
    } else
        ble_n = ble_snapshot(ble_list, 40);
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, "Bluetooth");
    /* Kontrolle: Antworten auf Scan-Anfragen (0 = Anfragen kommen nicht an) */
    if (ble_mode == BLE_SELECT && ble_index() >= 0)
        snprintf(s, sizeof(s), "%d/%d", ble_index() + 1, ble_n);
    else
        snprintf(s, sizeof(s), "%d", ble_n);
    text_right(LCD_W - 4, 2, 2, C_TEXT, s);
    const char *st = ble_status();
    if (st)
        text_center(100, 2, RGB(255, 80, 60), st);
    else if (!ble_n)
        text_center(100, 2, C_DIM, TR(S_SCANNING));
    int worst = 0;
    for (int i = 0; i < ble_n; i++)
        if (ble_list[i].alarm > worst && !ble_stale(&ble_list[i])) worst = ble_list[i].alarm;
    /* Beim Auswählen mitscrollen, damit das gewählte Gerät sichtbar bleibt */
    int idx = ble_mode == BLE_SELECT ? ble_index() : -1;
    if (idx < 0) ble_first = 0;
    else if (idx < ble_first) ble_first = idx;
    else if (idx >= ble_first + BLE_ROWS) ble_first = idx - BLE_ROWS + 1;
    memset(ble_row_bars, 0, sizeof(ble_row_bars));
    for (int r = 0; r < BLE_ROWS && ble_first + r < ble_n; r++) {
        const ble_dev_t *d = &ble_list[ble_first + r];
        int y = BLE_ROW_Y(r);
        ble_row_bars[r] = (int8_t)(NSTAGES - (stage_of(d->rssi) - stages));
        ble_row_stale[r] = ble_stale(d);
        char a[16];
        const char *l = d->label;
        if (!l[0]) {
            snprintf(a, sizeof(a), "? %02X:%02X:%02X", d->addr[2], d->addr[1], d->addr[0]);
            l = a;
        }
        /* Kategorie klein rechts in der Zeile, der Name wird gekürzt, bis er daneben passt.
         * Unbekannte Geräte bekommen hier kein Label (nur beim Peilen). */
        const char *cn = cat_name(d->cat);
        char nm[sizeof(d->label) + 16];
        const char *full = l;     /* ungekürzt, für die Laufschrift */
        int room = LCD_W - 72;    /* Platz für den Namen in Pixeln, ohne Kategorie bis zum Rollbalken */
        if (cn) {
            /* Tracker: darunter, wie lange er schon zu hören ist */
            char since[12];
            bool two = tracker_since(d, since, sizeof(since));
            int cw = lcd_text_width(cn, 1);
            uint16_t cc = ble_row_stale[r] ? RGB(80, 80, 90) : C_DIM;
            text_right(LCD_W - 8, two ? y : y + 6, 1, cc, cn);
            if (two) {
                text_right(LCD_W - 8, y + 13, 1, cc, since);
                if (lcd_text_width(since, 1) > cw) cw = lcd_text_width(since, 1);
            }
            room = LCD_W - 8 - cw - 7 - 64;
        }
        /* Namen kürzen, bis er neben die Kategorie bzw. vor den Rollbalken passt */
        snprintf(nm, sizeof(nm), "%s", l);
        for (int k = strlen(nm); k > 0 && lcd_text_width(nm, 2) > room;) {
            nm[--k] = 0;
            while (k > 0 && ((uint8_t)nm[k - 1] & 0xC0) == 0x80) nm[--k] = 0; /* kein halbes Umlaut-Zeichen */
            if (k > 0 && ((uint8_t)nm[k - 1] & 0xC0) == 0xC0) nm[--k] = 0;
        }
        l = nm;
        char run[40];
        if (ble_mode == BLE_SELECT && ble_first + r == idx) { /* angewählt: ganzer Name als Laufschrift */
            marquee(run, sizeof(run), full, room / lcd_text_width("M", 2), sel_start(d->addr));
            l = run;
        }
        text(64, y, 2, ble_row_stale[r] ? RGB(80, 80, 90) : alarm_color(d->alarm, d->label[0]), l);
    }
    /* Unten: Farberklärung, sobald ein Tracker auftaucht, sonst Bedienhinweis */
    if (ble_mode == BLE_SELECT)
        text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BT_LOCATE));
    else if (worst == 2)
        text(4, FOOT_Y + 2, 2, RGB(255, 60, 40), TR(S_BT_RED));
    else if (worst == 1)
        text(4, FOOT_Y + 2, 2, RGB(255, 200, 0), TR(S_BT_YELLOW));
    else if (ble_n)
        text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BT_SELECT));
    lcd_render(ble_row, NULL, texts, ntext);
}

/* Peilen: Statt einer dBm-Zahl eine grobe Entfernungsstufe und ein Trend "wärmer/kälter".
 * Bluetooth-Pegel schwanken je nach Haltung und Körper um 5-10 dB; was beim Suchen hilft,
 * ist die Veränderung. Trend = schneller minus langsamer Mittelwert über die Meldungen. */
#define BLE_MIN_DBM (-100)
#define BLE_SPAN_DB 70
/* Peilbild (Bluetooth, WLAN): Name 30, Angaben 56, Stufe 82-130, Balken 132-158 mit dBm rechts,
 * Trend 162, Hinweis 188, alles groß wie in der Spektrum-Peilung */
#define BLE_BAR_Y 132
#define BLE_BAR_H 26
#define BLE_BAR_X1 (LCD_W - 66) /* rechts daneben die dBm-Zahl */
#define BLE_TREND_Y 162
static float ble_fast, ble_slow; /* gleitende Mittel, dBm */
static uint32_t ble_pkts;        /* zuletzt verarbeitete Meldung */
static bool ble_rate_reset;      /* beim Start des Peilens: Mittelwerte neu */
static bool ble_fresh;
static int ble_trend;            /* +1 wärmer, -1 kälter, 0 gleich */

static int rssi_x(int dbm) {
    int v = dbm - BLE_MIN_DBM;
    if (v < 0) v = 0;
    if (v > BLE_SPAN_DB) v = BLE_SPAN_DB;
    return 6 + v * (BLE_BAR_X1 - 6) / BLE_SPAN_DB;
}

static void ble_lock_row(uint16_t *row, int y, void *ctx) {
    fill(row, y < HEAD_H || y >= FOOT_Y ? C_BAR : C_BG);
    int show = (int)lroundf(ble_fast);
    if (y >= BLE_BAR_Y && y < BLE_BAR_Y + BLE_BAR_H) {
        uint16_t c = ble_fresh ? stage_of(show)->color : C_GRID;
        for (int x = 6; x < rssi_x(show); x++) row[x] = c;
        int mx = rssi_x(ble_lock_max); /* Höchstwert-Strich */
        if (ble_lock_max > BLE_MIN_DBM && mx < BLE_BAR_X1) row[mx] = row[mx + 1] = C_TEXT;
        for (int i = 0; i < NSTAGES - 1; i++) /* Stufengrenzen */
            if (y >= BLE_BAR_Y + BLE_BAR_H - 6) row[rssi_x(stages[i].min_dbm)] = C_DIM;
    }
    /* Trendpfeil links neben dem Wort: Dreieck nach oben (wärmer) oder unten (kälter) */
    if (ble_fresh && ble_trend && y >= BLE_TREND_Y && y < BLE_TREND_Y + 24) {
        int r = y - BLE_TREND_Y, half = ble_trend > 0 ? r / 2 : (23 - r) / 2;
        uint16_t c = ble_trend > 0 ? RGB(255, 90, 40) : RGB(90, 160, 255);
        for (int x = 40 - half; x <= 40 + half; x++) row[x] = c;
    }
}

/* Peilansicht für Bluetooth und WLAN. pkts zählt die Messwerte; nur ein neuer Wert
 * bewegt die Mittelwerte. */
static void draw_locate(const char *title, bool found, uint32_t age, int rssi, uint32_t pkts, const char *label,
                        uint16_t label_color, const char *sub, const char *note) {
    ble_fresh = found && age < 5;
    static int64_t name_t0; /* Laufschrift des Namens: beginnt mit jeder neuen Peilung */
    if (ble_rate_reset) name_t0 = esp_timer_get_time();
    if (found) {
        if (ble_rate_reset) {
            ble_rate_reset = false;
            ble_fast = ble_slow = rssi;
            ble_pkts = pkts;
        }
        if (pkts != ble_pkts) { /* neue Meldung */
            ble_pkts = pkts;
            ble_fast += 0.35f * (rssi - ble_fast);
            ble_slow += 0.07f * (rssi - ble_slow);
        }
        float diff = ble_fast - ble_slow;
        ble_trend = diff > 3 ? 1 : diff < -3 ? -1 : 0;
        if ((int)lroundf(ble_fast) > ble_lock_max) ble_lock_max = (int)lroundf(ble_fast);
    }
    int show = (int)lroundf(ble_fast);
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, title);
    /* Name, Angaben (Kategorie/Adresse bzw. Kanal/Hersteller) und Hinweis groß und hell wie in der
     * Spektrum-Peilung; was nicht in die Zeile passt, läuft durch */
    int fit = (LCD_W - 8) / lcd_text_width("M", 2);
    char line[40];
    if (marquee(line, sizeof(line), label, fit, name_t0)) text(4, 30, 2, label_color, line);
    else text_center(30, 2, label_color, line);
    if (marquee(line, sizeof(line), sub, fit, name_t0)) text(4, 56, 2, C_TEXT, line);
    else text_center(56, 2, C_TEXT, line);
    if (found) {
        const stage_t *st = stage_of(show);
        text_center(82, 3, ble_fresh ? st->color : C_DIM, TR(st->name));
        snprintf(s, sizeof(s), "%d", show); /* dBm rechts neben dem Balken */
        text_right(LCD_W - 4, BLE_BAR_Y + 1, 2, ble_fresh ? C_TEXT : C_DIM, s);
        if (!ble_fresh)
            text_center(BLE_TREND_Y, 2, C_DIM, TR(S_NO_SIGNAL));
        else if (ble_trend)
            text(62, BLE_TREND_Y, 2, ble_trend > 0 ? RGB(255, 90, 40) : RGB(90, 160, 255), ble_trend > 0 ? TR(S_WARMER) : TR(S_COLDER));
        else
            text_center(BLE_TREND_Y, 2, C_TEXT, TR(S_STEADY));
        if (note) { /* z. B. "da seit 14 min"; höchstens 16 Zeichen, sonst Laufschrift */
            if (marquee(line, sizeof(line), note, fit, name_t0)) text(4, 188, 2, C_TEXT, line);
            else text_center(188, 2, C_TEXT, line);
        }
    } else
        text_center(82, 3, C_DIM, TR(S_GONE));
    text(4, FOOT_Y + 2, 2, C_DIM, TR(S_BACK));
    if (found && age >= 3) { /* Gerät schweigt: wie lange schon */
        snprintf(s, sizeof(s), "%u s", (unsigned)age);
        text_right(LCD_W - 4, FOOT_Y + 2, 2, RGB(255, 200, 0), s);
    }
    lcd_render(ble_lock_row, NULL, texts, ntext);
}

static void draw_ble_lock(void) {
    ble_dev_t d;
    bool found = ble_get(ble_addr, &d);
    uint32_t age = found ? (ble_now_ms() - d.seen_ms) / 1000 : 0;
    if (found) {
        if (d.label[0]) snprintf(ble_lock_label, sizeof(ble_lock_label), "%s", d.label);
        ble_lock_alarm = d.alarm;
        ble_lock_cat = d.cat;
    }
    const char *cn = cat_name(ble_lock_cat);
    char sub[32];
    snprintf(sub, sizeof(sub), "%s %02X:%02X:%02X", cn ? cn : TR(S_UNKNOWN), ble_addr[2], ble_addr[1], ble_addr[0]);
    char since[12], note[48];
    bool has = found && tracker_since(&d, since, sizeof(since));
    if (has) snprintf(note, sizeof(note), TR(S_BT_SINCE), since);
    draw_locate(TR(S_BT_LOCK), found, age, found ? d.rssi : 0, found ? d.pkts : 0,
                ble_lock_label[0] ? ble_lock_label : TR(S_UNKNOWN), alarm_color(ble_lock_alarm, ble_lock_label[0]), sub,
                has ? note : NULL);
}

/* Tasten auf der Bluetooth-Seite. Rückgabe false: wie sonst behandeln (Seitenwechsel). */
/* ---------- WLAN-Seite ----------
 * Netze in der Nähe mit Signalbalken und Kanal, stärkstes oben; hoch/runter blättert. */
static wifi_net_t wifi_list[32];
static int wifi_n, wifi_first, wifi_mode = BLE_LIST; /* Liste, Auswahl, Peilen wie bei Bluetooth */
static int64_t wifi_drawn;
static int8_t wifi_row_bars[BLE_ROWS];
static uint8_t wifi_bssid[6]; /* ausgewähltes Netz */
static char wifi_lock_label[34];
static int wifi_index(void) {
    for (int i = 0; i < wifi_n; i++)
        if (!memcmp(wifi_list[i].bssid, wifi_bssid, 6)) return i;
    return -1;
}

static void wifi_row(uint16_t *row, int y, void *ctx) {
    text_row_bg(row, y, ctx);
    int i = wifi_index() - wifi_first;
    if (wifi_mode == BLE_SELECT && i >= 0 && i < BLE_ROWS && y >= BLE_ROW_Y(i) - 2 && y < BLE_ROW_Y(i) + 27)
        fill(row, RGB(40, 50, 110));
    for (int r = 0; r < BLE_ROWS; r++) { /* Signalbalken wie in der Bluetooth-Liste */
        int y0 = BLE_ROW_Y(r) + 23, n = wifi_row_bars[r];
        if (n <= 0 || y > y0 || y < y0 - 21) continue;
        uint16_t c = stages[NSTAGES - n].color;
        for (int b = 0; b < NSTAGES; b++) {
            int h = 4 + b * 5;
            if (y <= y0 - h) continue;
            for (int x = 6 + b * 11; x < 6 + b * 11 + 8; x++) row[x] = b < n ? c : C_GRID;
        }
    }
    if (wifi_n > BLE_ROWS && y >= BLE_LIST_Y0 && y < BLE_LIST_Y1) { /* Rollbalken */
        int h = BLE_LIST_Y1 - BLE_LIST_Y0;
        int t0 = BLE_LIST_Y0 + wifi_first * h / wifi_n, t1 = BLE_LIST_Y0 + (wifi_first + BLE_ROWS) * h / wifi_n;
        uint16_t c = y >= t0 && y < t1 ? C_TEXT : C_GRID;
        for (int x = LCD_W - 5; x < LCD_W - 1; x++) row[x] = c;
    }
}

static void draw_wifi(void) {
    if (wifi_mode == BLE_SELECT) { /* Reihenfolge bleibt stehen, nur Werte frisch */
        for (int i = 0; i < wifi_n; i++) {
            wifi_net_t w;
            if (wifi_get(wifi_list[i].bssid, &w)) wifi_list[i] = w;
        }
        int idx = wifi_index();
        if (idx >= 0 && idx < wifi_first) wifi_first = idx;
        if (idx >= wifi_first + BLE_ROWS) wifi_first = idx - BLE_ROWS + 1;
    } else
        wifi_n = wifi_snapshot(wifi_list, 32);
    if (wifi_first > wifi_n - BLE_ROWS) wifi_first = wifi_n - BLE_ROWS;
    if (wifi_first < 0) wifi_first = 0;
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, TR(S_WIFI));
    snprintf(s, sizeof(s), "%d", wifi_n);
    text_right(LCD_W - 4, 2, 2, C_TEXT, s);
    if (!wifi_n) text_center(100, 2, C_DIM, TR(S_SCANNING));
    memset(wifi_row_bars, 0, sizeof(wifi_row_bars));
    for (int r = 0; r < BLE_ROWS && wifi_first + r < wifi_n; r++) {
        const wifi_net_t *w = &wifi_list[wifi_first + r];
        int y = BLE_ROW_Y(r);
        wifi_row_bars[r] = (int8_t)(NSTAGES - (stage_of(w->rssi) - stages));
        snprintf(s, sizeof(s), "%s%d", TR(S_CH_SHORT), w->channel);
        text_right(LCD_W - 8, y, 2, C_DIM, s);
        /* Name kürzen, bis er vor die Kanalnummer passt */
        int room = LCD_W - 8 - lcd_text_width(s, 2) - 10 - 64;
        char name[40];
        if (wifi_mode == BLE_SELECT && wifi_first + r == wifi_index()) /* angewählt: Laufschrift */
            marquee(name, sizeof(name), w->ssid[0] ? w->ssid : TR(S_HIDDEN), room / lcd_text_width("M", 2),
                    sel_start(w->bssid));
        else {
            snprintf(name, sizeof(name), "%s", w->ssid[0] ? w->ssid : TR(S_HIDDEN));
            for (int l = strlen(name); l > 0 && lcd_text_width(name, 2) > room; l--) name[l - 1] = 0;
        }
        text(64, y, 2, w->ssid[0] ? C_TEXT : C_DIM, name);
    }
    if (wifi_n) text(4, FOOT_Y + 2, 2, C_DIM, TR(wifi_mode == BLE_SELECT ? S_BT_LOCATE : S_BT_SELECT));
    lcd_render(wifi_row, NULL, texts, ntext);
}

static void draw_wifi_lock(void) {
    wifi_net_t w;
    bool found = wifi_get(wifi_bssid, &w);
    uint32_t age = found ? (uint32_t)((esp_timer_get_time() - w.seen_us) / 1000000) : 0;
    /* Kanal und Hersteller aus der Adresse (keiner bei Zufallsadresse); zu lang: Laufschrift */
    char sub[40];
    const char *mk = oui_vendor(wifi_bssid);
    snprintf(sub, sizeof(sub), "%s%d%s%s", TR(S_CH_SHORT), found ? w.channel : 0, mk ? " " : "", mk ? mk : "");
    draw_locate(TR(S_WIFI_LOCK), found, age, found ? w.rssi_raw : 0, found ? w.hits : 0,
                wifi_lock_label[0] ? wifi_lock_label : TR(S_HIDDEN), wifi_lock_label[0] ? C_TEXT : C_DIM, sub, NULL);
}

/* Tasten auf der WLAN-Seite: wie Bluetooth. Liste: hoch/runter blättert, Mitte wählt aus;
 * Auswahl: hoch/runter, Mitte peilt; beim Peilen wird nur noch dessen Kanal gescannt. */
static bool handle_wifi(uint8_t e) {
    wifi_drawn = 0;
    if (wifi_mode == BLE_LIST) {
        if (e == EV_UP && wifi_first > 0) wifi_first--;
        if (e == EV_DOWN && wifi_first + BLE_ROWS < wifi_n) wifi_first++;
        if (e == EV_CENTER && wifi_n) {
            wifi_mode = BLE_SELECT;
            memcpy(wifi_bssid, wifi_list[wifi_first].bssid, 6); /* oberste sichtbare Zeile */
        }
        return e != EV_LEFT && e != EV_RIGHT; /* links/rechts: Seite wechseln */
    }
    if (wifi_mode == BLE_SELECT) {
        int i = wifi_index();
        if ((e == EV_UP || e == EV_DOWN) && wifi_n) {
            i = i < 0 ? 0 : e == EV_UP ? (i > 0 ? i - 1 : 0) : (i < wifi_n - 1 ? i + 1 : i);
            memcpy(wifi_bssid, wifi_list[i].bssid, 6);
        } else if (e == EV_CENTER && i >= 0) {
            wifi_mode = BLE_LOCK;
            ble_lock_max = BLE_MIN_DBM;
            ble_rate_reset = true;
            snprintf(wifi_lock_label, sizeof(wifi_lock_label), "%s", wifi_list[i].ssid);
            wifi_list_focus(wifi_list[i].channel);
        } else if (e == EV_CENTER_LONG)
            wifi_mode = BLE_LIST;
        return true;
    }
    if (e == EV_CENTER || e == EV_CENTER_LONG) { /* Peilen beenden */
        wifi_mode = BLE_LIST;
        wifi_list_focus(0);
    }
    return true;
}

static bool handle_ble(uint8_t e) {
    ble_drawn = 0; /* sofort neu zeichnen */
    if (ble_mode == BLE_LIST) {
        if (e == EV_CENTER && ble_n) {
            ble_mode = BLE_SELECT;
            memcpy(ble_addr, ble_list[0].addr, 6); /* oben steht der wichtigste Fund */
        }
        return e != EV_LEFT && e != EV_RIGHT; /* links/rechts: Seite wechseln */
    }
    if (ble_mode == BLE_SELECT) {
        if ((e == EV_UP || e == EV_DOWN) && ble_n) {
            int i = ble_index();
            i = i < 0 ? 0 : e == EV_UP ? (i > 0 ? i - 1 : 0) : (i < ble_n - 1 ? i + 1 : i);
            memcpy(ble_addr, ble_list[i].addr, 6);
        } else if (e == EV_CENTER && ble_index() >= 0) {
            int i = ble_index();
            ble_mode = BLE_LOCK;
            ble_lock_max = BLE_MIN_DBM;
            ble_rate_reset = true;
            snprintf(ble_lock_label, sizeof(ble_lock_label), "%s", ble_list[i].label);
            ble_lock_alarm = ble_list[i].alarm;
            ble_lock_cat = ble_list[i].cat;
        } else if (e == EV_CENTER_LONG)
            ble_mode = BLE_LIST;
        return true;
    }
    if (e == EV_CENTER || e == EV_CENTER_LONG) ble_mode = BLE_LIST; /* Peilen beenden */
    return true;
}

/* ---------- Gerätetest: "Funkt dieses Gerät?" ----------
 * Drei Messungen: Gerät an, aus, wieder an. Wann genug gemessen ist, entscheidet die Petze:
 * die erste Messung mindestens T_MIN_S, dann sobald T_QUIET_S lang kein neuer Höchstwert kam,
 * spätestens T_MAX_S; die beiden anderen dauern genauso lang.
 * Auswertung (kalibriert an Messungen mit Handy-Hotspot und Gegenproben, 4.12.2026):
 * Fenster so breit wie ein Funkkanal (WLAN 20 MHz, DECT 1,7 MHz), alle ~1 MHz versetzt. Je
 * Stichprobe zählt ein Fenster als belegt, wenn darin irgendwo ein LAUTER Funkstoß war
 * (T_WIN_LVL über Grund: so laut ist praktisch nur ein Gerät direkt neben der Petze). Fund,
 * wenn die Belegung in BEIDEN An-Messungen statistisch deutlich über der Aus-Messung liegt
 * (Zwei-Anteile-z-Wert >= T_Z, kleinerer der beiden Werte). */
enum { T_IDLE, T_ON1, T_ASK_OFF, T_OFF, T_ASK_ON, T_ON2, T_RESULT };
#define T_MIN_S    10
#define T_QUIET_S  5
#define T_MAX_S    30
#define T_MIN_LVL  40 /* 20 dB: neuer Höchstwert verlängert die erste Messung */
#define T_WIN_LVL  60 /* 30 dB über Grund */
#define T_Z10      30 /* z-Wert x10 */
#define T_STEP     3  /* Fensterabstand in Spalten (2,4 GHz ~1 MHz) */
#define T_NWIN     80
#define T_FINDS    5
/* Der Gerätetest prüft DECT, 2,4 GHz und 2484-2500 MHz über dem WLAN-Band (nRF24-Module
 * senden bis 2525 MHz). LTE bleibt draußen: Ein Handy sendet in 1-ms-Häppchen, die kurzen
 * Mitschnitte treffen sie zu selten für eine sichere Ja/Nein-Aussage (am Gerät: deutlich im
 * Spektrum, im Test "kein Unterschied"); ein Handy in der Nähe würde den Test auch nur stören. */
#define T_VIEWS    3
#define T_GAP      2 /* Ansicht 2484-2500 MHz: nur im Test, ein Abschnitt */
static const view_t t_gap = {"2,5 GHz", 2484000, 2500000, 1, {2492}, 8, 0, 0};
static const view_t *const t_views[T_VIEWS] = {&bands[0], &bands[1], &t_gap};
static int t_state = T_IDLE;
static int64_t t_start_us, t_new_us; /* Beginn, letzter neuer Höchstwert */
static int t_len_s;                  /* Dauer jeder Messung (aus der ersten) */
static int t_view;                   /* abwechselnd gemessene Ansicht */
static uint8_t t_max[3][T_VIEWS][LCD_W];   /* [an/aus/an][Ansicht][Spalte], 0,5 dB über Grund */
static uint16_t t_whits[3][T_VIEWS][T_NWIN]; /* belegte Stichproben je Fenster */
static uint16_t t_frames[3][T_VIEWS];
typedef struct { int view, khz, excess; } t_find_t; /* excess: z-Wert x10 */
static t_find_t t_find[T_FINDS];
static int t_nfind, t_diag_z;

static int t_seconds(void) { return (int)((esp_timer_get_time() - t_start_us) / 1000000); }
static int t_phase(void) { return t_state == T_ON1 ? 0 : t_state == T_OFF ? 1 : 2; }
static bool t_running(void) { return t_state == T_ON1 || t_state == T_OFF || t_state == T_ON2; }
static int t_win_cols(int v) { /* Fensterbreite in Spalten: ein Funkkanal (nRF24 bei 2 Mbit/s: 2 MHz) */
    int w = (v == T_GAP ? 2000 : is_wifi_view(t_views[v]) ? 20000 : 1728) / col_width_khz(t_views[v]);
    return w < 1 ? 1 : w;
}
static int t_nwin(int v) {
    int n = (LCD_W - t_win_cols(v)) / T_STEP + 1;
    return n > T_NWIN ? T_NWIN : n;
}

static void t_begin(int state) {
    t_state = state;
    int p = t_phase();
    memset(t_max[p], 0, sizeof(t_max[0]));
    memset(t_whits[p], 0, sizeof(t_whits[0]));
    memset(t_frames[p], 0, sizeof(t_frames[0]));
    t_start_us = t_new_us = esp_timer_get_time();
}

static float t_z(int ha, int na, int hb, int nb) { /* z-Wert: Anteil a größer als Anteil b? */
    if (na <= 0 || nb <= 0) return 0;
    float pa = (float)ha / na, pb = (float)hb / nb, pp = (float)(ha + hb) / (na + nb);
    float var = pp * (1 - pp) * (1.0f / na + 1.0f / nb);
    return (pa - pb) / sqrtf(var > 1e-6f ? var : 1e-6f);
}

static void t_analyze(void) {
    static int16_t zs[T_VIEWS][T_NWIN];
    t_diag_z = 0;
    for (int v = 0; v < T_VIEWS; v++)
        for (int i = 0; i < t_nwin(v); i++) {
            int n0 = t_frames[0][v], n1 = t_frames[1][v], n2 = t_frames[2][v];
            float za = t_z(t_whits[0][v][i], n0, t_whits[1][v][i], n1);
            float zb = t_z(t_whits[2][v][i], n2, t_whits[1][v][i], n1);
            int z = (int)lroundf(10 * (za < zb ? za : zb));
            if (z > t_diag_z) t_diag_z = z;
            zs[v][i] = z >= T_Z10 ? z : 0;
        }
    /* Die deutlichsten Funde; Nachbarfenster desselben Signals überspringen */
    for (t_nfind = 0; t_nfind < T_FINDS; t_nfind++) {
        int bv = 0, bi = 0, bz = 0;
        for (int v = 0; v < T_VIEWS; v++)
            for (int i = 0; i < t_nwin(v); i++)
                if (zs[v][i] > bz) bz = zs[v][i], bv = v, bi = i;
        if (!bz) break;
        t_find[t_nfind] = (t_find_t){bv, col_khz(t_views[bv], bi * T_STEP + t_win_cols(bv) / 2), bz};
        int k = t_win_cols(bv) / T_STEP;
        for (int j = bi - k; j <= bi + k; j++)
            if (j >= 0 && j < T_NWIN) zs[bv][j] = 0;
    }
}

/* Eine Stichprobe (col_code[] und Grundwert f der Ansicht v) in Phase p einrechnen */
static void t_ingest(int p, int v, int f) {
    static uint8_t lvl[LCD_W];
    for (int x = 0; x < LCD_W; x++) {
        int l = col_code[x] - f;
        uint8_t lv = l < 0 ? 0 : l > 255 ? 255 : (uint8_t)l;
        lvl[x] = lv;
        if (lv > t_max[p][v][x]) {
            if (lv >= T_MIN_LVL && lv >= t_max[p][v][x] + 4) t_new_us = esp_timer_get_time(); /* +2 dB */
            t_max[p][v][x] = lv;
        }
    }
    int w = t_win_cols(v);
    for (int i = 0; i < t_nwin(v); i++) { /* Fenster belegt, wenn irgendwo darin laut */
        for (int x = i * T_STEP; x < i * T_STEP + w && x < LCD_W; x++)
            if (lvl[x] >= T_WIN_LVL) {
                t_whits[p][v][i]++;
                break;
            }
    }
    t_frames[p][v]++;
}

static void t_measure_step(void) {
    int p = t_phase(), v = t_view;
    t_view = (t_view + 1) % T_VIEWS;
    if (!measure_view(t_views[v])) return;
    t_ingest(p, v, median_cols());
    /* Genug gemessen? */
    int sec = t_seconds(), quiet = (int)((esp_timer_get_time() - t_new_us) / 1000000);
    if (t_state == T_ON1 && ((sec >= T_MIN_S && quiet >= T_QUIET_S) || sec >= T_MAX_S)) {
        t_len_s = sec;
        t_state = T_ASK_OFF;
    } else if (t_state == T_OFF && sec >= t_len_s)
        t_state = T_ASK_ON;
    else if (t_state == T_ON2 && sec >= t_len_s) {
        t_analyze();
        t_state = T_RESULT;
    }
}

static void draw_test(void) {
    ntext = 0;
    char s[40];
    text(4, 2, 2, C_ACCENT, TR(S_TEST));
    int sec = t_seconds();
    const char *foot = NULL;
    switch (t_state) {
    case T_IDLE:
        text_center(40, 2, C_TEXT, TR(S_T_PLACE_1));
        text_center(68, 2, C_TEXT, TR(S_T_PLACE_2));
        text_center(96, 2, C_TEXT, TR(S_T_PLACE_3));
        text_center(140, 2, C_ACCENT, TR(S_T_ON_1));
        text_center(168, 2, C_ACCENT, TR(S_T_ON_2));
        text_center(196, 1, C_DIM, TR(S_T_BANDS)); /* was der Test abdeckt: kein Mobilfunk */
        foot = TR(S_T_MEASURE);
        break;
    case T_ON1:
    case T_OFF:
    case T_ON2: {
        static const int step[3] = {S_T_STEP1, S_T_STEP2, S_T_STEP3};
        text_center(40, 2, C_TEXT, TR(step[t_phase()]));
        text_center(80, 3, t_state == T_OFF ? RGB(90, 160, 255) : RGB(255, 130, 0), TR(S_T_BUSY));
        if (t_state == T_ON1)
            snprintf(s, sizeof(s), "%d s", sec);
        else
            snprintf(s, sizeof(s), TR(S_T_LEFT), t_len_s - sec > 0 ? t_len_s - sec : 0);
        text_center(140, 2, C_TEXT, s);
        text_center(176, 2, C_DIM, TR(S_T_WAIT));
        foot = TR(S_T_CANCEL);
        break;
    }
    case T_ASK_OFF:
        text_center(36, 2, C_DIM, TR(S_T_ENOUGH));
        text_center(70, 2, C_TEXT, TR(S_T_NOW));
        text_center(100, 3, RGB(90, 160, 255), TR(S_T_OFF));
        foot = TR(S_T_IS_OFF);
        break;
    case T_ASK_ON:
        text_center(36, 2, C_DIM, TR(S_T_ALMOST));
        text_center(70, 2, C_TEXT, TR(S_T_AGAIN));
        text_center(100, 3, RGB(255, 130, 0), TR(S_T_ON));
        text_center(160, 2, C_TEXT, TR(S_T_UNTIL_1));
        text_center(186, 2, C_TEXT, TR(S_T_UNTIL_2));
        foot = TR(S_T_RUNS);
        break;
    case T_RESULT:
        if (t_nfind) {
            /* Nur das Band mit dem deutlichsten Unterschied: Frequenzen sind im Nahbereich
             * unzuverlässig (ein starker Sender erzeugt Spiegelbilder, auch im DECT-Bild).
             * Das andere Band nur, wenn es dort fast genauso deutlich war (mind. 3/4). */
            static const int hint[T_VIEWS][2] = {{S_T_HINT_D1, S_T_HINT_D2}, {S_T_HINT_W1, S_T_HINT_W2},
                                                 {S_T_HINT_N1, S_T_HINT_N2}};
            int bv = t_find[0].view, be = t_find[0].excess, other = -1;
            for (int i = 1; i < t_nfind; i++)
                if (t_find[i].view != bv && t_find[i].excess >= be * 3 / 4) other = t_find[i].view;
            text_center(34, 2, RGB(255, 40, 40), TR(S_T_FOUND));
            text_center(68, 3, C_TEXT, vname(t_views[bv]));
            text_center(124, 2, C_DIM, TR(hint[bv][0]));
            text_center(150, 2, C_DIM, TR(hint[bv][1]));
            if (other >= 0) {
                snprintf(s, sizeof(s), TR(S_T_ALSO), vname(t_views[other]));
                text_center(182, 2, C_ACCENT, s);
            }
        } else {
            text_center(44, 3, RGB(0, 200, 120), TR(S_T_NONE_1));
            text_center(100, 2, RGB(0, 200, 120), TR(S_T_NONE_2));
            text_center(156, 2, C_DIM, TR(S_T_RARE_1));
            text_center(182, 2, C_DIM, TR(S_T_RARE_2));
        }
        foot = TR(S_T_NEW);
        break;
    }
    if (foot) text(4, FOOT_Y + 2, 2, C_DIM, foot);
    lcd_render(text_row_bg, NULL, texts, ntext);
}

/* Tasten auf der Testseite. Rückgabe false: wie sonst behandeln (Seitenwechsel). */
static bool handle_test(uint8_t e) {
    bool busy = t_state != T_IDLE && t_state != T_RESULT;
    if (e == EV_LEFT || e == EV_RIGHT) return busy; /* während des Tests nicht wegblättern */
    if (e == EV_CENTER_LONG) t_state = T_IDLE;     /* abbrechen */
    if (e != EV_CENTER) return true;                /* hoch/runter: Verstärkung bleibt fest */
    switch (t_state) {
    case T_IDLE: t_begin(T_ON1); break;
    case T_ASK_OFF: t_begin(T_OFF); break;
    case T_ASK_ON: t_begin(T_ON2); break;
    case T_RESULT: t_state = T_IDLE; break;
    default: break; /* während der Messung: Petze entscheidet selbst */
    }
    return true;
}

static int64_t home_drawn; /* 0 = Startseite neu zeichnen */

static void handle(uint8_t e) {
    home_drawn = 0;
    if (view == VIEW_SPECTRUM && sel == PAGE_BLE && handle_ble(e)) return;
    if (view == VIEW_SPECTRUM && sel == PAGE_WIFI && handle_wifi(e)) return;
    if (view == VIEW_SPECTRUM && sel == PAGE_TEST && handle_test(e)) return;
    if (view == VIEW_SPECTRUM && sel == PAGE_HOME) {
        if (home_diag) { /* Entwicklerseite: runter = Mitschnitt in µs, sonst zurück zur Info */
            if (e != EV_LEFT && e != EV_RIGHT) {
                home_diag = (home_diag == 1 && e == EV_DOWN) ? 2 : 0;
                return;
            }
        } else if (home_info && e == EV_DOWN) {
            home_diag = 1;
            return;
        }
        if (e == EV_UP || e == EV_DOWN) { /* Sprache wechseln */
            oxo_lang = (oxo_lang + (e == EV_UP ? LANGS - 1 : 1)) % LANGS;
            lang_save();
            return;
        }
        if (e == EV_CENTER_LONG) return;
        if (e == EV_CENTER) {
            home_info = !home_info;
            return;
        }
        home_info = false; /* links/rechts: weiterblättern */
        home_diag = 0;
    }
    /* Peilen: eigene Belegung von links/rechts/Mitte */
    if (view == VIEW_SPECTRUM && mode != MODE_SPECTRUM) {
        if (mode == MODE_SELECT && (e == EV_LEFT || e == EV_RIGHT)) {
            mark_x = next_peak(mark_x, e == EV_LEFT ? -1 : 1);
            mark_chan = -1;
            return;
        }
        if (mode == MODE_SELECT && (e == EV_UP || e == EV_DOWN)) { /* Kanal für Kanal */
            chan_step(e == EV_UP ? 1 : -1);
            return;
        }
        if (mode == MODE_SELECT && e == EV_CENTER) {
            mode = MODE_LOCK;
            lock_start();
            return;
        }
        if (e == EV_CENTER || e == EV_CENTER_LONG) {
            mode = MODE_SPECTRUM;
            floor_code = -1;
            return;
        }
        if (e == EV_LEFT || e == EV_RIGHT) return;
        /* hoch/runter: Verstärkung wie gewohnt */
        if (e == EV_UP) gain = gain + 4 > (int)oxo_radio_gain_max() ? (int)oxo_radio_gain_max() : gain + 4;
        if (e == EV_DOWN) gain = gain < 4 ? 0 : gain - 4;
        lock_max = 0;
        return;
    }
    switch (e) {
    case EV_LEFT: { /* Seiten: die SDR-Ansichten, dahinter Bluetooth (sel == BAND_COUNT) */
        int n = view == VIEW_SPECTRUM ? PAGES : BAND_COUNT;
        sel = (sel + n - 1) % n;
        break;
    }
    case EV_RIGHT: {
        int n = view == VIEW_SPECTRUM ? PAGES : BAND_COUNT;
        sel = (sel + 1) % n;
        break;
    }
    case EV_UP:
        gain = gain + 4 > (int)oxo_radio_gain_max() ? (int)oxo_radio_gain_max() : gain + 4;
        break;
    case EV_DOWN:
        gain = gain < 4 ? 0 : gain - 4;
        break;
    case EV_CENTER:
        if (sel >= PAGE_BLE) break; /* auf Bluetooth- und Testseite ohne Funktion */
        if (view == VIEW_SPECTRUM) {
            mode = MODE_SELECT;
            mark_x = peak_col(); /* stärkste Spitze als Startpunkt */
            mark_chan = -1;
            if (is_wifi_view(&bands[sel])) wifi_names_pending = true; /* bei jedem Betreten frisch scannen */
        } else
            view = VIEW_SPECTRUM;
        break;
    case EV_CENTER_LONG:
        if (sel >= PAGE_BLE) break;
        view = view == VIEW_SPECTRUM ? VIEW_OVERVIEW : VIEW_SPECTRUM;
        memset(hold, 0, sizeof(hold));
        for (int i = 0; i < BAND_COUNT; i++) ov[i].valid = false;
        break;
    }
    if (e == EV_LEFT || e == EV_RIGHT || e == EV_UP || e == EV_DOWN) {
        memset(hold, 0, sizeof(hold));
        memset(waterfall, 0, sizeof(waterfall));
        floor_code = -1;
    }
}

static void ui_task(void *arg) {
    if (!lcd_init()) {
        vTaskDelete(NULL);
        return;
    }
    lcd_render(splash_img_row, NULL, NULL, 0); /* Startbild */
    int64_t splash_t = esp_timer_get_time();
    heat_init();
    dsp_init();
    dsp_start();
    int64_t rest = 2500000 - (esp_timer_get_time() - splash_t);
    if (rest > 0) vTaskDelay(pdMS_TO_TICKS(rest / 1000));
    sel = PAGE_HOME; /* Start auf der Startseite */
    lang_load();
    bool host_shown = false;
    for (;;) {
        uint8_t e;
        while (xQueueReceive(events, &e, 0) == pdTRUE) handle(e);
        bool host = esp_timer_get_time() - oxo_host_seen_us < 5000000;
        if (host || xSemaphoreTake(oxo_radio_lock, 0) != pdTRUE) {
            if (!host_shown) {
                draw_host();
                host_shown = true;
            }
            tuned_mhz = 0; /* Der PC hat womöglich umgestimmt */
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }
        if (host_shown) {
            oxo_radio_defaults();
            host_shown = false;
        }
        static bool ble_on;
        bool want_ble = view == VIEW_SPECTRUM && sel == PAGE_BLE;
        if (ble_on && !want_ble) { /* zurück zum SDR: Bluetooth aus, WLAN-Treiber neu */
            ble_shutdown();
            ble_on = false;
            oxo_radio_after_bt();
            tuned_mhz = 0;
        }
        static bool wifi_on;
        bool want_wifi = view == VIEW_SPECTRUM && sel == PAGE_WIFI;
        if (wifi_on && !want_wifi) { /* zurück zum SDR wie nach Bluetooth */
            wifi_list_end();
            wifi_on = false;
            oxo_radio_after_bt();
            tuned_mhz = 0;
        }
        if (want_wifi) {
            if (!wifi_on) {
                oxo_radio_release(); /* Funkteil aus dem SDR-Zustand holen */
                wifi_list_begin();
                wifi_on = true;
                wifi_drawn = 0;
                wifi_first = 0;
                wifi_mode = BLE_LIST;
            }
            wifi_list_poll();
            if (esp_timer_get_time() - wifi_drawn > (wifi_mode == BLE_LOCK ? 150000 : wifi_mode == BLE_SELECT ? 250000 : 500000)) {
                if (wifi_mode == BLE_LOCK) draw_wifi_lock();
                else draw_wifi();
                wifi_drawn = esp_timer_get_time();
            }
            xSemaphoreGive(oxo_radio_lock);
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }
        if (want_ble) {
            if (!ble_on) {
                ble_scan_stop();     /* Funkteil erst neu einrichten, wenn Bluetooth ruht */
                oxo_radio_release(); /* sonst bleibt der Sender aus und die Verstärkung fest */
                ble_scan_start();
                ble_on = true;
                ble_drawn = 0;
            }
            if (esp_timer_get_time() - ble_drawn > (ble_mode == BLE_LOCK ? 200000 : ble_mode == BLE_SELECT ? 250000 : 500000)) {
                if (ble_mode == BLE_LOCK) draw_ble_lock();
                else draw_ble();
                ble_drawn = esp_timer_get_time();
            }
            xSemaphoreGive(oxo_radio_lock);
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }
        if (view == VIEW_SPECTRUM && sel == PAGE_HOME) {
            if (!home_drawn || esp_timer_get_time() - home_drawn > 1000000) {
                draw_home();
                home_drawn = esp_timer_get_time();
            }
            xSemaphoreGive(oxo_radio_lock);
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }
        if (view == VIEW_SPECTRUM && sel == PAGE_TEST) {
            static int64_t t_drawn;
            bool run = t_running();
            if (run) t_measure_step();
            if (run || esp_timer_get_time() - t_drawn > 300000) {
                draw_test();
                t_drawn = esp_timer_get_time();
            }
            xSemaphoreGive(oxo_radio_lock);
            vTaskDelay(run ? 1 : pdMS_TO_TICKS(50));
            continue;
        }
        if (view == VIEW_SPECTRUM && mode == MODE_LOCK) {
            tune_mhz(lock_tune);
            if (measure(&lock_band, 16)) draw_lock();
        } else if (view == VIEW_SPECTRUM && mode == MODE_SELECT && wifi_names_pending) {
            /* Einmal alle Kanäle nach WLANs absuchen, dann zurück zum SDR wie nach der WLAN-Seite */
            wifi_names_pending = false;
            wifi_names_scanning = true;
            draw_spectrum();
            lcd_wait();
            oxo_radio_release();
            wifi_list_begin();
            int64_t t0 = esp_timer_get_time();
            while (wifi_last_full_us() < t0 && esp_timer_get_time() - t0 < 4000000) {
                vTaskDelay(pdMS_TO_TICKS(50));
                wifi_list_poll();
            }
            wifi_list_end();
            oxo_radio_after_bt();
            tuned_mhz = 0;
            wifi_names_scanning = false;
        } else if (view == VIEW_SPECTRUM) {
            memset(&prof_cur, 0, sizeof(prof_cur));
            int64_t pt = prof_t0();
            if (measure_view(&bands[sel])) {
                int64_t pd = prof_t0();
                draw_spectrum();
                prof_cur.draw = esp_timer_get_time() - pd;
                prof_cur.total = esp_timer_get_time() - pt;
                prof_fold(sel);
            }
        } else {
            overview_step();
            draw_overview();
        }
        xSemaphoreGive(oxo_radio_lock);
        vTaskDelay(1);
    }
}

/* Messskript für den Gerätetest: "OXOCOLS v" misst Ansicht v genau wie die Petze (gleiche
 * Abstimmungen, Verstärkung, Auswertung) und antwortet "COLS v Grund Spalten..." in Hex,
 * je Spalte ein Byte in 0,5-dB-Schritten. */
bool oxo_ui_command(const char *line) {
    unsigned v;
    if (sscanf(line, "OXOCOLS %u", &v) != 1) return false;
    if (v >= (unsigned)BAND_COUNT || !measure_view(&bands[v])) {
        oxo_reply("ERR oxocols\n", 12);
        return true;
    }
    char out[32 + 2 * LCD_W];
    int n = snprintf(out, sizeof(out), "COLS %u %02x %d ", v, median_cols(), gain);
    for (int x = 0; x < LCD_W; x++) n += snprintf(out + n, sizeof(out) - n, "%02x", col_code[x]);
    if (n < (int)sizeof(out)) out[n++] = '\n';
    oxo_reply(out, n);
    return true;
}

void oxo_ui_start(void) {
    gpio_config_t in = {
        .pin_bit_mask = (1ULL << JOY_UP) | (1ULL << JOY_DOWN) | (1ULL << JOY_LEFT) | (1ULL << JOY_RIGHT) |
                        (1ULL << JOY_CENTER),
        .mode = GPIO_MODE_INPUT,
    };
    gpio_config(&in);
    events = xQueueCreate(8, 1);
    xTaskCreate(joy_task, "joy", 2048, NULL, 2, NULL);
    xTaskCreatePinnedToCore(ui_task, "ui", 6144, NULL, 1, NULL, 1); /* Messung auf Kern 1, Zeichnen auf Kern 0 */
}

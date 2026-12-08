"""Oxocard: gemerkte Kalibrierung je Frequenz (rx_recalibrate_cached) und ihr Aufruf in tune_rx.

Seit 1.1/1.2 kalibriert die Petze im 2,4-GHz-Band nur einmal in der Mitte und lädt bei DECT
die Messung je Abstimmung zurück, statt neu zu messen. Diese Tests prüfen das am PC; die PHY
ist nachgebildet: set_rx_gain_table misst nur, wenn Bit 0x100 oder 0x20000 gelöscht ist."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

MAIN = Path(__file__).resolve().parents[1] / 'main'


def run(tmp, files, sources, defines):
    p = Path(tmp)
    for name, text in files.items():
        (p / name).parent.mkdir(parents=True, exist_ok=True)
        (p / name).write_text(text)
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', *defines, '-I' + tmp,
                    '-I' + str(MAIN / 'common'), '-I' + str(MAIN), *sources, '-o', str(p / 'check')],
                   check=True)
    subprocess.run([str(p / 'check')], check=True)


@unittest.skipUnless(shutil.which('cc'), 'Host C compiler unavailable')
class OxoCalibration(unittest.TestCase):
    def test_cache_measures_once_and_restores(self):
        vendor = r'''
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <sys/lock.h>
#include "rx_recalibration.h"
#include "rx_lo.h"
unsigned char phy_rxbb_dc[16], phy_rxrf_dc[136];
uint32_t chip7_sleep_params[1];
static int locked;
static int64_t now_us;
static unsigned measured, generated, written, table_mhz;
_lock_t phy_get_lock(void) { return &locked; }
void _lock_acquire(_lock_t *p) { assert(*p == &locked && !locked); locked = 1; }
void _lock_release(_lock_t *p) { assert(*p == &locked && locked); locked = 0; }
int64_t esp_timer_get_time(void) { return now_us; }
unsigned ram_chip_i2c_readReg(unsigned b, unsigned h, unsigned r) { (void)b; (void)h; (void)r; return 0; }
void ram_chip_i2c_writeReg(unsigned b, unsigned h, unsigned r, unsigned v) { (void)b; (void)h; (void)r; (void)v; }

/* Nachbildung der PHY: 0x100/0x20000 gelöscht = Gleichanteil messen (jede Messung liefert
 * andere Werte), 0x200 = Tabelle rechnen, 0x20 = in den Verstärkungsspeicher schreiben. */
#define MEASURE 0x20100u
void set_rx_gain_table(unsigned mhz, unsigned x) {
    assert(locked && x == 0);
    table_mhz = mhz;
    if ((chip7_sleep_params[0] & MEASURE) != MEASURE) {
        measured++;
        memset(phy_rxbb_dc, (int)(mhz + 7 * measured), sizeof phy_rxbb_dc);
        memset(phy_rxrf_dc, (int)(mhz + 11 * measured), sizeof phy_rxrf_dc);
    }
    if (!(chip7_sleep_params[0] & 0x200)) generated++;
    if (!(chip7_sleep_params[0] & 0x20)) written++;
    chip7_sleep_params[0] |= 0x20320u;
}
/* Wie der ESP32-Zweig in rx_recalibration.c: alles neu, IQ-Bit 0x400 bleibt */
void rx_recalibrate_locked(unsigned mhz) {
    assert(locked);
    chip7_sleep_params[0] &= ~0x20320u;
    set_rx_gain_table(rx_lo_plan(mhz).mhz, 0);
}

static unsigned char bb[2][16], rf[2][136];
static void save(int i) { memcpy(bb[i], phy_rxbb_dc, 16); memcpy(rf[i], phy_rxrf_dc, 136); }
static int same(int i) { return !memcmp(bb[i], phy_rxbb_dc, 16) && !memcmp(rf[i], phy_rxrf_dc, 136); }

int main(void) {
    chip7_sleep_params[0] = 0x20720u; /* alles gültig, IQ-Bit 0x400 gesetzt */
    now_us = 5000000; /* DECT läuft frühestens einige Sekunden nach dem Start */
    /* Erste Abstimmungen messen (DECT 1882/1902 MHz, LO x1,2) */
    rx_recalibrate_cached(1882);
    assert(measured == 1 && table_mhz == 2258 && !rx_recalibration_stale());
    save(0);
    rx_recalibrate_cached(1902);
    assert(measured == 2 && table_mhz == 2282);
    save(1);
    /* Rückkehr innerhalb 60 s: zurückladen, Tabelle neu schreiben, nicht messen */
    now_us = 15000000;
    unsigned g = generated, w = written;
    rx_recalibrate_cached(1882);
    assert(measured == 2 && same(0) && table_mhz == 2258);
    assert(generated == g + 1 && written == w + 1);
    assert(chip7_sleep_params[0] & 0x400u);
    assert(!rx_recalibration_stale() && !locked);
    rx_recalibrate_cached(1902);
    assert(measured == 2 && same(1) && table_mhz == 2282);
    /* Ändert die PHY selbst etwas, bleibt das sichtbar; Zurückladen heilt es */
    phy_rxbb_dc[3] ^= 1;
    assert(rx_recalibration_stale());
    rx_recalibrate_cached(1902);
    assert(measured == 2 && same(1) && !rx_recalibration_stale());
    /* Nach 60 s wird neu gemessen */
    now_us = 64999999;
    rx_recalibrate_cached(1882);
    assert(measured == 2);
    now_us = 65000000;
    rx_recalibrate_cached(1882);
    assert(measured == 3 && !same(0));
    /* Verwerfen: danach wird wieder gemessen */
    rx_cal_cache_clear();
    rx_recalibrate_cached(1882);
    assert(measured == 4);
    /* Vier Plätze; ist alles belegt, fliegt der älteste Eintrag */
    rx_cal_cache_clear();
    unsigned m = measured;
    for (unsigned f = 1000; f < 1004; f++) { now_us = 100000000 + f; rx_recalibrate_cached(f); }
    assert(measured == m + 4);
    rx_recalibrate_cached(1000);               /* noch da */
    assert(measured == m + 4);
    now_us = 100002000; rx_recalibrate_cached(1004); /* verdrängt 1000, den ältesten */
    assert(measured == m + 5);
    now_us = 100002001; rx_recalibrate_cached(1000); /* neu, verdrängt 1001 */
    assert(measured == m + 6);
    rx_recalibrate_cached(1002); rx_recalibrate_cached(1003); rx_recalibrate_cached(1004);
    assert(measured == m + 6);
    rx_recalibrate_cached(1001);
    assert(measured == m + 7);
    assert(!locked);
}
'''
        files = {
            'sdkconfig.h': '',
            'sys/lock.h': '#pragma once\ntypedef void *_lock_t;\n'
                          'void _lock_acquire(_lock_t *);\nvoid _lock_release(_lock_t *);\n',
            'esp_private/phy.h': '#include <sys/lock.h>\n_lock_t phy_get_lock(void);\n',
            'esp_timer.h': '#pragma once\n#include <stdint.h>\nint64_t esp_timer_get_time(void);\n',
            'vendor.c': vendor,
        }
        with tempfile.TemporaryDirectory() as tmp:
            run(tmp, files, [str(MAIN / 'common/rx_calibration_state.c'), str(Path(tmp) / 'vendor.c')],
                ['-DCONFIG_IDF_TARGET_ESP32=1', '-DCONFIG_ESP_SDR_OXOCARD=1'])

    def test_tune_rx_calls_cache_only_when_needed(self):
        source = (MAIN / 'targets/esp32/receiver.c').read_text()
        first = source.index('static void tune_rx(')
        helper = (source[source.index('static unsigned calibrated_mhz;'):source.index('static bool rx_ready;')] +
                  source[source.index('static void tune_rx(', first + 1):source.index('#define IQ_BUFFER')])
        check = r'''
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include "rx_lo.h"
static bool stale;
static unsigned calls, last, clears;
bool rx_recalibration_stale(void) { return stale; }
void rx_recalibrate(unsigned mhz) { (void)mhz; assert(0); } /* die Oxocard nimmt nur die gemerkte */
void rx_recalibrate_cached(unsigned mhz) { calls++; last = mhz; stale = false; }
void rx_cal_cache_clear(void) { clears++; }
static unsigned ckgen = 0x63, cap = 0xb0;
unsigned ram_chip_i2c_readReg(unsigned b, unsigned h, unsigned r) { (void)h; (void)r; return b == 0x65 ? ckgen : cap; }
void ram_chip_i2c_writeReg(unsigned b, unsigned h, unsigned r, unsigned v) { (void)h; (void)r; if (b == 0x65) ckgen = v; else cap = v; }
void esp_rom_delay_us(unsigned us) { (void)us; }
void set_chanfreq(unsigned f, unsigned m) { (void)f; (void)m; }
void rom_set_rf_freq_offset(unsigned c, unsigned f, int o) { (void)c; (void)f; (void)o; }
unsigned rtc_clk_xtal_freq_get(void) { return 40; }
HELPER
int main(void) {
    /* 2,4 GHz: fünf Abschnitte, eine Kalibrierung in der Bandmitte, auch über mehrere Bilder */
    const unsigned seg[] = {2402, 2422, 2442, 2462, 2482};
    for (int round = 0; round < 3; round++)
        for (int i = 0; i < 5; i++) tune_rx(seg[i]);
    assert(calls == 1 && last == 2442);
    tune_rx(2400); tune_rx(2484);
    assert(calls == 1);
    tune_rx(2399);
    assert(calls == 2 && last == 2399);
    tune_rx(2601);
    assert(calls == 3 && last == 2601);
    /* Seite 2,5 GHz: alle fünf Abschnitte teilen die Kalibrierung bei 2535 MHz */
    { static const unsigned b7[] = {2493, 2510, 2527, 2544, 2562};
      for (int i = 0; i < 5; i++) tune_rx(b7[i]); }
    assert(calls == 4 && last == 2535);
    /* DECT: jeder Wechsel fragt den Speicher, die gleiche Frequenz nicht */
    calls = 0;
    tune_rx(1882); tune_rx(1882);
    assert(calls == 1 && last == 1882);
    tune_rx(1902);
    assert(calls == 2 && last == 1902);
    tune_rx(1882);
    assert(calls == 3 && last == 1882 && clears == 0);
    /* Hat die PHY bei gleicher Frequenz selbst nachkalibriert: Gemerktes verwerfen, neu */
    stale = true;
    tune_rx(1882);
    assert(clears == 1 && calls == 4 && last == 1882 && !stale);
    /* Zurück ins 2,4-GHz-Band */
    tune_rx(2412);
    assert(calls == 5 && last == 2442);
    assert(ckgen == 0x63); /* Wahlschalter wieder im Normalbetrieb */
}
'''.replace('HELPER', helper)
        with tempfile.TemporaryDirectory() as tmp:
            run(tmp, {'check.c': check}, [str(Path(tmp) / 'check.c')],
                ['-DCONFIG_IDF_TARGET_ESP32=1', '-DCONFIG_ESP_SDR_OXOCARD=1', '-Wno-unused-function'])


if __name__ == '__main__':
    unittest.main()

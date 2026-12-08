"""Funkpetze: WLAN-Hersteller aus der MAC-Adresse (oxo_oui.c) am PC prüfen."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'main' / 'oxocard' / 'oxo_oui.c'

CASES = [  # Adresse, erwarteter Name (None = keiner)
    ('00:04:0E:12:34:56', 'AVM'),
    ('2C:91:AB:00:00:01', 'AVM'),
    ('50:C7:BF:AA:BB:CC', 'Tp-Link'),
    ('F0:9F:C2:01:02:03', 'Ubiquiti'),
    ('00:55:DA:10:00:00', 'KoolPOS'),             # MA-M (28 Bit)
    ('70:B3:D5:22:A0:00', 'Shishido'),             # MA-S (36 Bit)
    ('2E:91:AB:00:00:01', None),                  # lokal vergeben (Gastnetz, Hotspot)
    ('00:55:DA:F0:00:00', None),                  # MA-M-Block ohne Eintrag: nicht "IEEE"
]


class Oui(unittest.TestCase):
    @unittest.skipUnless(shutil.which('cc'), 'Host C compiler unavailable')
    def test_vendor(self):
        rows = []
        for mac, want in CASES:
            b = ','.join('0x' + x for x in mac.split(':'))
            rows.append(f'{{"{mac}", {{{b}}}, {"NULL" if want is None else chr(34) + want + chr(34)}}}')
        harness = r'''
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "oxo_oui.h"
#include "oxo_oui_data.h"
struct c { const char *mac; uint8_t a[6]; const char *want; };
static const struct c cases[] = { %s };
static int sorted32(const uint32_t *k, int n) { for (int i = 1; i < n; i++) if (k[i] <= k[i - 1]) return 0; return 1; }
int main(void) {
    int bad = 0;
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        const char *got = oui_vendor(cases[i].a);
        if (cases[i].want ? (!got || strcmp(got, cases[i].want)) : got != NULL) {
            printf("%%s: %%s statt %%s\n", cases[i].mac, got ? got : "NULL", cases[i].want ? cases[i].want : "NULL");
            bad++;
        }
    }
    if (!sorted32(oui24_key, OUI24_COUNT) || !sorted32(oui28_key, OUI28_COUNT)) { printf("unsortiert\n"); bad++; }
    for (int i = 1; i < OUI36_COUNT; i++) if (oui36_key[i] <= oui36_key[i - 1]) { printf("36 unsortiert\n"); bad++; break; }
    for (const char *p = oui_names; p < oui_names + sizeof(oui_names) - 1; p++)
        if (*p && (*p < 32 || *p > 126)) { printf("kein ASCII\n"); bad++; break; }
    return bad;
}
''' % ',\n'.join(rows)
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / 'h.c'
            exe = Path(tmp) / 'h'
            src.write_text(harness)
            subprocess.run(['cc', '-std=c99', '-Wall', '-Werror', '-fsanitize=address,undefined',
                            '-I', str(SRC.parent), str(src), str(SRC), '-o', str(exe)], check=True)
            run = subprocess.run([str(exe)], capture_output=True, text=True)
            self.assertEqual(run.returncode, 0, run.stdout + run.stderr)


if __name__ == '__main__':
    unittest.main()

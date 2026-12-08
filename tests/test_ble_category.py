"""Funkpetze: BLE-Kategorien (oxo_ble_cat.c) am PC prüfen.

BTHome- und MiBeacon-Daten stammen aus den Tests von bthome-ble und xiaomi-ble,
die übrigen Pakete sind nach den jeweiligen Formatbeschreibungen gebaut."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'main' / 'oxocard' / 'oxo_ble_cat.c'
NONE, BEACON, SENSOR, TRACKER = 0, 1, 2, 3


def ad(t, payload):
    return bytes([len(payload) + 1, t]) + payload


def svc(uuid, payload):
    return ad(0x16, uuid.to_bytes(2, 'little') + payload)


def apple(payload):
    return ad(0xFF, b'\x4c\x00' + payload)


FLAGS = ad(0x01, b'\x06')
CASES = [
    ('leer', b'', NONE),
    ('nur Flags und Name', FLAGS + ad(0x09, b'Radio'), NONE),
    ('Laenge 0', b'\x00\x01\x06', NONE),
    ('abgeschnitten', bytes([10, 0x16, 0xaa, 0xfe, 0x40]), NONE),
    # Tracker
    ('AirTag getrennt', apple(b'\x12\x19\x10' + bytes(25) ), TRACKER),
    ('AirTag beim Besitzer', apple(b'\x12\x02\x14\x00'), TRACKER),
    ('Find-My-Zubehoer', apple(b'\x12\x02\x24\x00'), TRACKER),
    ('iPhone/Mac (Find My Typ 0)', apple(b'\x12\x02\x04\x00'), NONE),
    ('AirPods (Find My Typ 3)', apple(b'\x12\x02\x34\x00'), NONE),
    ('Apple Nearby', apple(b'\x10\x05\x01\x18\x00\x00\x00'), NONE),
    ('Tile Dienstliste', FLAGS + ad(0x03, b'\xed\xfe'), TRACKER),
    ('Tile neu Dienstdaten', svc(0xFD84, b'\x01\x02'), TRACKER),
    ('SmartTag', svc(0xFD5A, b'\x10' + bytes(12)), TRACKER),
    ('Chipolo', FLAGS + ad(0x03, b'\x33\xfe'), TRACKER),
    ('Chipolo in langer Liste', ad(0x02, b'\x0f\x18\x33\xfe'), TRACKER),
    ('Google FMDN', svc(0xFEAA, b'\x40' + bytes(20)), TRACKER),
    ('Google FMDN Schutzmodus', svc(0xFEAA, b'\x41' + bytes(20)), TRACKER),
    # Sensoren
    ('BTHome v2', svc(0xFCD2, b'\x40\x04\x13\x8a\x01'), SENSOR),
    ('BTHome v2 verschluesselt', svc(0xFCD2, b'\x41\xc8i\xd3~\xa5\xf8\x8e\'\x16)\xec\xf2z\x85'), SENSOR),
    ('BTHome v2 Ausloeser', svc(0xFCD2, b'\x44\x3a\x01'), SENSOR),
    ('FCD2 ohne Version 2', svc(0xFCD2, b'\x20\x04\x13'), NONE),
    ('MiBeacon (keine Vermutung)', svc(0xFE95, b'0X[\x05\x02H<\xd48\xc1\xa4\x08'), NONE),
    # Beacons
    ('iBeacon', FLAGS + apple(b'\x02\x15' + bytes(16) + b'\x00\x01\x00\x02\xc5'), BEACON),
    ('iBeacon zu kurz', apple(b'\x02\x15' + bytes(4)), NONE),
    ('Eddystone UID', ad(0x03, b'\xaa\xfe') + svc(0xFEAA, b'\x00\xe8' + bytes(16)), BEACON),
    ('Eddystone URL', svc(0xFEAA, b'\x10\xe8\x03test\x07'), BEACON),
    ('Eddystone TLM', svc(0xFEAA, b'\x20\x00' + bytes(12)), BEACON),
    ('Eddystone EID', svc(0xFEAA, b'\x30\xe8' + bytes(8)), BEACON),
    ('FEAA unbekannter Rahmen', svc(0xFEAA, b'\x50\x00'), NONE),
    # Mehrere Elemente: das höchste zählt (NimBLE behielte nur das letzte)
    ('FMDN vor BTHome', svc(0xFEAA, b'\x41' + bytes(4)) + svc(0xFCD2, b'\x40\x01\x5d'), TRACKER),
    ('BTHome vor Eddystone', svc(0xFCD2, b'\x40\x01\x5d') + svc(0xFEAA, b'\x10\x00\x00'), SENSOR),
]


class BleCategory(unittest.TestCase):
    @unittest.skipUnless(shutil.which('cc'), 'Host C compiler unavailable')
    def test_categories(self):
        rows = []
        for name, data, want in CASES:
            arr = ','.join(str(b) for b in data) or '0'
            rows.append(f'{{"{name}", (const uint8_t[]){{{arr}}}, {len(data)}, {want}}}')
        harness = r'''
#include <stdio.h>
#include <stdint.h>
#include "oxo_ble_cat.h"
struct c { const char *name; const uint8_t *d; uint8_t n; uint8_t want; };
static const struct c cases[] = { %s };
int main(void) {
    int bad = 0;
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        uint8_t got = ble_category(cases[i].d, cases[i].n);
        if (got != cases[i].want) { printf("%%s: %%d statt %%d\n", cases[i].name, got, cases[i].want); bad++; }
    }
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

    @unittest.skipUnless(shutil.which('cc'), 'Host C compiler unavailable')
    def test_company_names(self):
        """Firmenkennungen: bekannte Namen, Ränder der Tabelle, unbekannte Kennung."""
        harness = r'''
#include <stdio.h>
#include <string.h>
#include "oxo_ble_cat.h"
#include "ble_company.h"
static int chk(unsigned id, const char *want) {
    const char *got = ble_company_name(id);
    if (want ? (!got || strcmp(got, want)) : got != NULL) { printf("%04X: %s statt %s\n", id, got ? got : "NULL", want ? want : "NULL"); return 1; }
    return 0;
}
int main(void) {
    int bad = chk(0x004C, "Apple") + chk(0x0075, "Samsung") + chk(0x0006, "Microsoft") + chk(0x00E0, "Google")
            + chk(0x038F, "Xiaomi") + chk(0x02E5, "Espressif Systems") + chk(0x0059, "Nordic") + chk(0x0000, "Ericsson")
            + chk(0xFFFF, NULL);
    for (int i = 0; i < BLE_CO_COUNT; i++) { /* sortiert, jeder Eintrag auffindbar, Namen passen ins Label */
        if (i && ble_co_id[i] <= ble_co_id[i - 1]) { printf("unsortiert bei %d\n", i); bad++; }
        const char *n = ble_company_name(ble_co_id[i]);
        if (!n || !n[0] || strlen(n) > 17) { printf("%04X: Name falsch\n", ble_co_id[i]); bad++; }
        for (const char *p = n; p && *p; p++) if (*p < 32 || *p > 126) { printf("%04X: kein ASCII\n", ble_co_id[i]); bad++; break; }
    }
    return bad;
}
'''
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

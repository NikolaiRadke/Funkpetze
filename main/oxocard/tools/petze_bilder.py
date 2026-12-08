#!/usr/bin/env python3
"""Funkpetze: Bildschirmfotos fürs README ohne Gerät erzeugen.

Übersetzt den echten Oberflächen- und Schriftcode (oxo_ui.c, oxo_lcd.c, oxo_text.c) am PC
mit einem C-Compiler und zeichnet die Szenen aus bildschirm/szenen.c. Braucht nur cc und
Python; Pillow nur für --uebersicht.

  petze_bilder.py                     alle Szenen auf Englisch nach docs/funkpetze
  petze_bilder.py --sprache de --ziel /tmp/bilder
  petze_bilder.py --pruefen           nur vergleichen: weichen die Bilder im Repo ab?
  petze_bilder.py --uebersicht        auch die Kacheln in 00_overview.png ersetzen
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
OXO = HERE.parent
MAIN = OXO.parent
DOCS = MAIN.parent / 'docs' / 'funkpetze'
LANGS = ['de', 'en', 'fr', 'it', 'es']
# Kachel (Spalte, Zeile) in 00_overview.png: 480er Kacheln im Abstand 490
OVERVIEW = {'01_start': (0, 0), '02_info': (1, 0), '07_bluetooth_list': (2, 1), '08_bluetooth_locate': (3, 1),
            '09_device_test_start': (0, 2), '10_device_test_switch_off': (1, 2),
            '11_device_test_result': (2, 2), '13_wifi_locate': (3, 2)}
STUBS = ['nvs.h', 'esp_heap_caps.h', 'dsps_fft2r.h', 'driver/gpio.h', 'esp_timer.h',
         'freertos/FreeRTOS.h', 'freertos/queue.h', 'freertos/task.h', 'freertos/semphr.h',
         'sdkconfig.h']


def build(tmp):
    """Szenenprogramm übersetzen; Schriftcode frisch aus oxo_lcd.c schneiden."""
    for h in STUBS:
        (tmp / 'stub' / h).parent.mkdir(parents=True, exist_ok=True)
        (tmp / 'stub' / h).write_text('#pragma once\n')
    lcd = (OXO / 'oxo_lcd.c').read_text()
    (tmp / 'lcd_text.inc').write_text(
        lcd[lcd.index('#define extra_cp font_extra_cp'):lcd.index('/* ---- Zeichnen auf Kern 0')])
    exe = tmp / 'szenen'
    cc = shutil.which('cc') or shutil.which('gcc')
    if not cc:
        sys.exit('Kein C-Compiler gefunden (cc/gcc).')
    subprocess.run([cc, '-std=gnu11', '-w', '-I' + str(tmp / 'stub'), '-I' + str(tmp), '-I' + str(HERE / 'bildschirm'),
                    '-I' + str(OXO), '-I' + str(MAIN / 'common'), '-I' + str(MAIN),
                    str(HERE / 'bildschirm' / 'szenen.c'), str(HERE / 'bildschirm' / 'sim.c'),
                    str(OXO / 'oxo_text.c'), str(OXO / 'oxo_oui.c'), str(OXO / 'oxo_ble_cat.c'), '-o', str(exe), '-lm'], check=True)
    return exe


def read_ppm(path):
    data = path.read_bytes()
    head = data.split(b'\n', 3)
    w, h = map(int, head[1].split())
    return w, h, head[3]


def write_png(path, w, h, rgb):
    raw = b''.join(b'\0' + rgb[y * w * 3:(y + 1) * w * 3] for y in range(h))
    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) +
                     chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def png_pixels(path):
    """RGB-Pixel einer PNG-Datei (8 Bit RGB/RGBA, wie die Bilder im Repo)."""
    data = path.read_bytes()
    pos, idat, w = 8, b'', 0
    while pos < len(data):
        n, t = struct.unpack('>I4s', data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if t == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', body[:10])
            if depth != 8 or ctype not in (2, 6):
                return None
            bpp = 3 if ctype == 2 else 4
        elif t == b'IDAT':
            idat += body
        pos += 12 + n
    raw, out, prev, stride = zlib.decompress(idat), bytearray(), bytearray(w * bpp), w * bpp
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b, c = prev[i], prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + b) & 255
            elif f == 3: line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        prev = line
        out += line if bpp == 3 else b''.join(line[i:i + 3] for i in range(0, stride, 4))
    return w, h, bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--sprache', default='en', choices=LANGS)
    ap.add_argument('--ziel', type=Path, default=DOCS)
    ap.add_argument('--pruefen', action='store_true', help='nur mit den Bildern im Ziel vergleichen')
    ap.add_argument('--uebersicht', action='store_true', help='Kacheln in 00_overview.png ersetzen (Pillow)')
    ap.add_argument('szenen', nargs='*', help='nur diese Szenen, z. B. 07_bluetooth_list')
    args = ap.parse_args()
    with tempfile.TemporaryDirectory() as t:
        tmp = Path(t)
        exe = build(tmp)
        out = tmp / 'out'
        out.mkdir()
        names = subprocess.run([str(exe), str(LANGS.index(args.sprache)), str(out), *args.szenen],
                               check=True, capture_output=True, text=True).stdout.split()
        bad = 0
        for name in names:
            w, h, rgb = read_ppm(out / f'{name}.ppm')
            target = args.ziel / f'{name}.png'
            if args.pruefen:
                old = png_pixels(target) if target.exists() else None
                same = old == (w, h, rgb)
                bad += not same
                print(f'{name}: {"gleich" if same else "WEICHT AB"}')
                continue
            args.ziel.mkdir(parents=True, exist_ok=True)
            write_png(target, w, h, rgb)
            print(f'{name}: {target}')
        if args.uebersicht and not args.pruefen:
            try:
                from PIL import Image
            except ImportError:
                sys.exit('Für --uebersicht wird Pillow gebraucht (pip install pillow).')
            ov_path = args.ziel / '00_overview.png'
            ov = Image.open(ov_path).convert('RGB')
            for name in names:
                if name in OVERVIEW:
                    c, r = OVERVIEW[name]
                    ov.paste(Image.open(args.ziel / f'{name}.png').convert('RGB'), (c * 490, r * 490))
            ov.save(ov_path, optimize=True)
            print(f'Übersicht: {ov_path}')
        return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())

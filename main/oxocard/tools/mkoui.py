#!/usr/bin/env python3
"""Funkpetze: WLAN-Herstellernamen (IEEE-OUI) als Tabelle für die Firmware.

Quelle: die IEEE-Listen MA-L, MA-M und MA-S, wie Wireshark sie in epan/manuf-data.c
zusammenfasst (dort steht der volle Firmenname neben einem eigenen Kurznamen):
  https://raw.githubusercontent.com/wireshark/wireshark/master/epan/manuf-data.c

  mkoui.py manuf-data.c                  schreibt ../oxo_oui_data.h

Die vollen Namen werden wie die Bluetooth-Firmennamen gekürzt (mkcompany.short).
"Private" und die Blöcke der IEEE Registration Authority ohne Untereintrag bleiben leer."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mkcompany import short  # noqa: E402

ROW = re.compile(r'^\s*\{\s*\{([^}]*)\},\s*"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)"\s*\}', re.M)
SKIP = {'private', 'ieee registration authority'}


def table(text, name):
    start = text.index(name)
    body = text[start:text.index('};', start)]
    out = []
    for m in ROW.finditer(body):
        key = [int(x, 16) for x in m.group(1).split(',') if x.strip()]
        full = m.group(3).encode().decode('unicode_escape').encode('latin-1').decode('utf-8', 'replace')
        if full.startswith('Officially Xerox'):  # Wiresharks Anmerkung zu 00:00:00, die IEEE nennt Xerox
            full = 'Xerox Corporation'
        out.append((key, full))
    return out


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    text = Path(sys.argv[1]).read_text(encoding='utf-8')
    raw = {24: table(text, 'global_manuf_oui24_table'), 28: table(text, 'global_manuf_oui28_table'),
           36: table(text, 'global_manuf_oui36_table')}
    names, index = [], {}

    def nid(full):
        s = short(full)
        if s not in index:
            index[s] = len(names)
            names.append(s)
        return index[s]

    rows = {}
    for bits, ents in raw.items():
        r = []
        for key, full in ents:
            if full.strip().lower() in SKIP:
                continue
            v = 0
            for b in key:
                v = v << 8 | b
            if bits == 28:
                v >>= 4      # 0x0055DA10 -> 0x0055DA1
            elif bits == 36:
                v >>= 4      # 5 Byte -> 36 Bit
            r.append((v, nid(full)))
        r.sort()
        assert all(a[0] < b[0] for a, b in zip(r, r[1:])), bits
        rows[bits] = r
    blob, offs = b'', []
    for n in names:
        offs.append(len(blob))
        blob += n.encode() + b'\0'
    L = ['/* Funkpetze: WLAN-Herstellernamen (IEEE MA-L, MA-M, MA-S), erzeugt von tools/mkoui.py aus',
         ' * Wiresharks epan/manuf-data.c. Nicht von Hand ändern. */', '#pragma once', '#include <stdint.h>', '']

    def arr(ctype, name, vals, fmt, per):
        L.append(f'static const {ctype} {name}[{len(vals)}] = {{')
        for i in range(0, len(vals), per):
            L.append('    ' + ', '.join(fmt(v) for v in vals[i:i + per]) + ',')
        L.append('};')

    for bits, ctype in ((24, 'uint32_t'), (28, 'uint32_t'), (36, 'uint64_t')):
        r = rows[bits]
        L.append(f'#define OUI{bits}_COUNT {len(r)}')
        arr(ctype, f'oui{bits}_key', [k for k, _ in r], lambda v: f'0x{v:X}' + ('ULL' if bits == 36 else ''), 10)
        arr('uint16_t', f'oui{bits}_name', [n for _, n in r], str, 16)
    assert len(names) < 65536
    arr('uint32_t', 'oui_name_off', offs, str, 12)
    L.append('static const char oui_names[] =')
    for i in range(0, len(names), 6):
        L.append('    "' + ''.join(n.replace('\\', '\\\\').replace('"', '\\"') + '\\000' for n in names[i:i + 6]) + '"')
    L[-1] += ';'
    dst = Path(__file__).resolve().parent.parent / 'oxo_oui_data.h'
    dst.write_text('\n'.join(L) + '\n')
    size = sum(len(rows[b]) * (4 if b < 36 else 8) + len(rows[b]) * 2 for b in rows) + len(offs) * 4 + len(blob)
    print(f'{dst}: {", ".join(f"{len(rows[b])} x {b} Bit" for b in rows)}, {len(names)} Namen, ~{size // 1024} KB')


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Funkpetze: Bluetooth-Firmenkennungen (Company Identifiers) als Tabelle für die Firmware.

Quelle: Bluetooth SIG, Assigned Numbers, company_identifiers.yaml
  https://bitbucket.org/bluetooth-SIG/public/raw/main/assigned_numbers/company_identifiers/company_identifiers.yaml

  mkcompany.py company_identifiers.yaml            schreibt ../ble_company.h

Die Namen werden für die Liste gekürzt: ASCII, ohne Klammerzusätze und Rechtsformen
(Inc., GmbH, Co., Ltd. ...), höchstens 17 Zeichen an Wortgrenzen."""
import re
import sys
import unicodedata
from pathlib import Path

MAXLEN = 17  # ble_dev_t.label hat 18 Byte
SUFFIX = re.compile(
    r'[\s,.]*\b(inc|incorporated|corp|corporation|company|co|ltd|limited|llc|l\.l\.c|gmbh|mbh|ag|kg|se|sa|s\.a|'
    r'sas|s\.a\.s|sarl|s\.r\.l|srl|spa|s\.p\.a|bv|b\.v|nv|n\.v|a/s|as|asa|ab|oy|oyj|ou|pty|plc|kk|k\.k|'
    r'pte|sdn bhd|bhd|s\.l|sl|s\.r\.o|sro|sp\. z o\.o|e\.k|ug)\.?$', re.I)


def ascii_name(s):
    for a, b in {'ä': 'ae', 'ö': 'oe', 'ü': 'ue', 'Ä': 'Ae', 'Ö': 'Oe', 'Ü': 'Ue', 'ß': 'ss',
                 '（': '(', '）': ')', '&amp;': '&'}.items():
        s = s.replace(a, b)
    s = unicodedata.normalize('NFKD', s).encode('ascii', 'ignore').decode()
    return re.sub(r'\s+', ' ', s).strip()


def short(name):
    s = ascii_name(name)
    s = re.sub(r'\s*\([^)]*\)\s*', ' ', s).strip()
    prev = None
    while prev != s:  # Rechtsformen von hinten abschneiden, auch mehrere ("Co., Ltd.", "GmbH & Co. KG")
        prev = s
        s = SUFFIX.sub('', s).strip(' ,.&-')
    if not s:
        s = ascii_name(name)
    if len(s) > MAXLEN:
        out = ''
        for w in s.split(' '):
            if len(out) + len(w) + (1 if out else 0) > MAXLEN:
                break
            out = (out + ' ' + w).strip()
        s = (out or s[:MAXLEN]).rstrip(' ,.&-')
    return s


def load(path):
    text = Path(path).read_text(encoding='utf-8')
    ent = re.findall(r"-\s*value:\s*(0x[0-9A-Fa-f]+)\s*\n\s*name:\s*(['\"])(.*?)\2\s*$", text, re.M)
    out = {}
    for v, q, n in ent:
        n = n.replace("''", "'") if q == "'" else n
        out[int(v, 16)] = n
    return out


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    ids = load(sys.argv[1])
    ids.pop(0xFFFF, None)  # Testkennung, kein Hersteller
    codes = sorted(ids)
    names = [short(ids[c]) for c in codes]
    blob, offs = b'', []
    for n in names:
        offs.append(len(blob))
        blob += n.encode() + b'\0'
    lines = ['/* Funkpetze: Bluetooth-Firmenkennungen, erzeugt von tools/mkcompany.py aus der Liste der',
             ' * Bluetooth SIG (Assigned Numbers, company_identifiers.yaml). Nicht von Hand ändern. */',
             '#pragma once', '#include <stdint.h>', '',
             f'#define BLE_CO_COUNT {len(codes)}',
             'static const uint16_t ble_co_id[BLE_CO_COUNT] = {']
    for i in range(0, len(codes), 12):
        lines.append('    ' + ', '.join(f'0x{c:04X}' for c in codes[i:i + 12]) + ',')
    lines += ['};', f'static const uint{"16" if len(blob) < 65536 else "32"}_t ble_co_off[BLE_CO_COUNT] = {{']
    for i in range(0, len(offs), 12):
        lines.append('    ' + ', '.join(str(o) for o in offs[i:i + 12]) + ',')
    lines += ['};', 'static const char ble_co_names[] =']
    for i in range(0, len(names), 6):
        part = ''.join(n.replace('\\', '\\\\').replace('"', '\\"') + '\\000' for n in names[i:i + 6])
        lines.append(f'    "{part}"')
    lines[-1] += ';'
    dst = Path(__file__).resolve().parent.parent / 'ble_company.h'
    dst.write_text('\n'.join(lines) + '\n')
    print(f'{dst}: {len(codes)} Kennungen, {len(blob)} Byte Namen')


if __name__ == '__main__':
    main()

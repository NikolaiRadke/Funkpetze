#!/usr/bin/env python3
"""Erzeugt splash.h (Startbild) aus splash.svg.

Braucht rsvg-convert (librsvg) und Pillow. Das Bild wird mit Kantenglättung auf 240x240 gerendert
und als RGB565 lauflängenkodiert gespeichert: je Lauf drei Bytes (Anzahl 1..255, Farbe low, high).
Aufruf: python3 mksplash.py   (im Ordner main/oxocard)
"""
import subprocess, tempfile, os
from PIL import Image

W = H = 240
here = os.path.dirname(os.path.abspath(__file__))
with tempfile.TemporaryDirectory() as tmp:
    png = os.path.join(tmp, "splash.png")
    subprocess.run(["rsvg-convert", "-w", str(W), "-h", str(H), os.path.join(here, "splash.svg"),
                    "-o", png], check=True)
    im = Image.open(png).convert("RGB")
    px = [im.getpixel((x, y)) for y in range(H) for x in range(W)]

v = [((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3) for r, g, b in px]
out, i = [], 0
while i < len(v):
    j = i
    while j < len(v) and v[j] == v[i] and j - i < 255:
        j += 1
    out += [j - i, v[i] & 0xFF, v[i] >> 8]
    i = j

with open(os.path.join(here, "splash.h"), "w") as f:
    f.write("/* Startbild (Maskottchen), erzeugt von mksplash.py aus splash.svg - nicht von Hand ändern.\n")
    f.write(f" * 240x240, RGB565 lauflängenkodiert: (Anzahl, Farbe low, Farbe high), {len(out)} Bytes. */\n")
    f.write("#pragma once\n#include <stdint.h>\n\nstatic const uint8_t splash_rle[] = {\n")
    for k in range(0, len(out), 24):
        f.write("    " + ", ".join(str(b) for b in out[k:k + 24]) + ",\n")
    f.write("};\n")
print(f"splash.h: {len(out)} Bytes")

# Große Schrift 13x24 (ASCII 32..126 + äöüÄÖÜß° + Akzente für FR/IT/ES) aus DejaVu Sans Mono Bold, 16 Bit je Zeile
import sys
from PIL import Image, ImageDraw, ImageFont
# Zusätzliche Zeichen für Französisch, Italienisch, Spanisch (gleiche Reihenfolge in beiden Schriften)
# Großbuchstaben mit Akzent: etwas kleiner gezeichnet, auf derselben Grundlinie, damit der
# Akzent noch in die Zeichenzelle passt (sonst wird er oben abgeschnitten)
UPPER_ACC = "ÀÂÇÈÉÊËÎÏÔÙÛÌÒÁÍÑÓÚŒ"
EXTRA = "àâçèéêëîïôùûìòáíñóúœ¡¿ÀÂÇÈÉÊËÎÏÔÙÛÌÒÁÍÑÓÚŒ"
W, H, SIZE = 13, 24, 21
font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", SIZE)
font_acc = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", 17)
chars = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜß°" + EXTRA)
out = ["/* 13x24-Bitmapschrift, erzeugt aus DejaVu Sans Mono Bold (Bitstream Vera License) */",
       "#pragma once", "#include <stdint.h>", f"#define FONT2_W {W}", f"#define FONT2_H {H}",
       f"static const uint16_t font2_bits[{len(chars)}][{H}] = {{"]
for ch in chars:
    img = Image.new("L", (W, H), 0)
    if ch in UPPER_ACC:  # gleiche Grundlinie wie die normale Schrift
        ImageDraw.Draw(img).text((0, -2 + font.getmetrics()[0]), ch, font=font_acc, fill=255, anchor="ls")
    else:
        ImageDraw.Draw(img).text((0, -2), ch, font=font, fill=255)
    rows = []
    for y in range(H):
        b = 0
        for x in range(W):
            if img.getpixel((x, y)) > 110: b |= 0x8000 >> x
        rows.append(b)
    out.append("    {" + ",".join(f"0x{r:04x}" for r in rows) + "}, /* " + (ch if ch not in "\\*/" else "?") + " */")
out.append("};")
open(sys.argv[1], "w", encoding="utf-8").write("\n".join(out) + "\n")

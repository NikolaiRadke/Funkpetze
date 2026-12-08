# Erzeugt eine 7x13-Bitmapschrift (ASCII 32..126 + äöüÄÖÜß° + Akzente für FR/IT/ES) aus DejaVu Sans Mono
import sys
from PIL import Image, ImageDraw, ImageFont
# Zusätzliche Zeichen für Französisch, Italienisch, Spanisch (gleiche Reihenfolge in beiden Schriften)
# Großbuchstaben mit Akzent: etwas kleiner gezeichnet, auf derselben Grundlinie, damit der
# Akzent noch in die Zeichenzelle passt (sonst wird er oben abgeschnitten)
UPPER_ACC = "ÀÂÇÈÉÊËÎÏÔÙÛÌÒÁÍÑÓÚŒ"
EXTRA = "àâçèéêëîïôùûìòáíñóúœ¡¿ÀÂÇÈÉÊËÎÏÔÙÛÌÒÁÍÑÓÚŒ"
W, H = 7, 13
font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 12)
font_acc = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 10)
chars = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜß°" + EXTRA)
out = ["/* 7x13-Bitmapschrift, erzeugt aus DejaVu Sans Mono (Bitstream Vera License) */",
       "#pragma once", "#include <stdint.h>", f"#define FONT_W {W}", f"#define FONT_H {H}",
       f"#define FONT_EXTRA \"{''.join(chars[95:])}\"",
       "static const uint16_t font_extra_cp[] = {" + ",".join(f"0x{ord(c):x}" for c in chars[95:]) + "};",
       f"static const uint8_t font_bits[{len(chars)}][{H}] = {{"]
for ch in chars:
    img = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(img)
    if ch in UPPER_ACC: # gleiche Grundlinie wie die normale Schrift
        d.text((0, -1 + font.getmetrics()[0]), ch, font=font_acc, fill=255, anchor="ls")
    else:
        d.text((0, -1), ch, font=font, fill=255)
    rows = []
    for y in range(H):
        b = 0
        for x in range(W):
            if img.getpixel((x, y)) > 110:
                b |= 0x80 >> x
        rows.append(b)
    out.append("    {" + ",".join(f"0x{r:02x}" for r in rows) + "}, /* " + (ch if ch not in "\\*/" else "?") + " */")
out.append("};")
open(sys.argv[1], "w", encoding="utf-8").write("\n".join(out) + "\n")

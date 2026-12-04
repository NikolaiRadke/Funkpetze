# Erzeugt eine 7x13-Bitmapschrift (ASCII 32..126 + äöüÄÖÜß°) aus DejaVu Sans Mono
import sys
from PIL import Image, ImageDraw, ImageFont
W, H = 7, 13
font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 12)
chars = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜß°")
out = ["/* 7x13-Bitmapschrift, erzeugt aus DejaVu Sans Mono (Bitstream Vera License) */",
       "#pragma once", "#include <stdint.h>", f"#define FONT_W {W}", f"#define FONT_H {H}",
       f"#define FONT_EXTRA \"{''.join(chars[95:])}\"",
       f"static const uint8_t font_bits[{len(chars)}][{H}] = {{"]
for ch in chars:
    img = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(img)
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

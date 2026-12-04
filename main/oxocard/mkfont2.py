# Große Schrift 13x24 (ASCII 32..126 + äöüÄÖÜß°) aus DejaVu Sans Mono Bold, 16 Bit je Zeile
import sys
from PIL import Image, ImageDraw, ImageFont
W, H, SIZE = 13, 24, 21
font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", SIZE)
chars = [chr(c) for c in range(32, 127)] + list("äöüÄÖÜß°")
out = ["/* 13x24-Bitmapschrift, erzeugt aus DejaVu Sans Mono Bold (Bitstream Vera License) */",
       "#pragma once", "#include <stdint.h>", f"#define FONT2_W {W}", f"#define FONT2_H {H}",
       f"static const uint16_t font2_bits[{len(chars)}][{H}] = {{"]
for ch in chars:
    img = Image.new("L", (W, H), 0)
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

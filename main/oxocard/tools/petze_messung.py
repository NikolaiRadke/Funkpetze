#!/usr/bin/env python3
"""Messreihe für die Funkpetze (Oxocard + ESP-SDR): rohe I/Q-Aufnahmen in eine ZIP-Datei.

Aufruf:  python3 petze_messung.py [/dev/ttyUSB0] [--notiz "Gigaset an, Router 2 m"]
Vorher/nachher:  python3 petze_messung.py --ab --freq 2455 --notiz "Zigbee-Fernbedienung"
         (erst Ruhe, dann während das Gerät aktiv ist; je --anzahl Aufnahmen)
Verstärkung kalibrieren:  python3 petze_messung.py --gainsweep --notiz "Gigaset 50 cm"
         (DECT-Basis ruhig hinlegen; Verstärkung 0..80 in 4er-Schritten, je 4 Aufnahmen)
Braucht nur pyserial (sudo apt install python3-serial). Dauer etwa 2-3 Minuten.
"""
import argparse, json, os, serial, sys, time, zipfile, zlib

N = 16380  # Samples je Aufnahme (Hardwaregrenze)
RATES = {0: 80, 1: 40}  # Rate-Code -> MS/s
FILTER = {"auto": "LPF AUTO", "67MHz": "LPF 8", "38MHz": "LPF 24", "offen": "LPF 0"}

# (Name, MHz, Rate-Code, Filter, Verstärkung, Anzahl)
PLAN = []
for name, mhz, rate in (("dect", 1890, 1), ("ism24", 2442, 0)):
    for flt in FILTER:
        PLAN.append((name, mhz, rate, flt, 40, 8))
for name, mhz in (("b1", 1950), ("b7", 2535)):
    for rate in (0, 1):
        PLAN.append((name, mhz, rate, "auto", 40, 4))
for gain in (20, 60, 80):
    PLAN.append(("ism24", 2442, 0, "67MHz", gain, 3))
# DECT-Stufe 1877-1895 MHz: wandert sie mit der Mittenfrequenz, ist sie ein Artefakt
for mhz in (1885, 1890, 1895):
    PLAN.append(("dectshift", mhz, 1, "38MHz", 40, 6))


class Petze:
    def __init__(self, port, baud):
        self.s = serial.Serial()
        self.s.port, self.s.baudrate, self.s.timeout = port, baud, 2
        self.s.dtr = self.s.rts = False  # Board nicht zurücksetzen
        self.s.open()
        time.sleep(2)
        self.sync()

    def sync(self):
        nonce = str(int(time.time() * 1000))
        for _ in range(5):
            self.s.reset_input_buffer()
            self.s.write(f"SYNC {nonce}\n".encode())
            deadline = time.time() + 2
            while time.time() < deadline:
                if self.s.readline().strip() == f"SYNC {nonce}".encode():
                    return
        sys.exit("Keine Antwort von der Oxocard (Port, Baudrate, Firmware?)")

    def cmd(self, line):
        self.s.write((line + "\n").encode())
        reply = self.s.readline().decode(errors="replace").strip()
        if not reply or reply.startswith("ERR"):
            raise RuntimeError(f"{line!r} -> {reply!r}")
        return reply

    def capture(self, n, rate):
        for attempt in range(4):
            head = self.cmd(f"CAP20 {n} {rate}").split()
            if head[0] != "DATA":
                raise RuntimeError(f"unerwartet: {head}")
            size = (int(head[1]) * 20 + 7) // 8
            data = self.s.read(size)
            if len(data) == size and zlib.crc32(data) == int(head[2], 16):
                return data, int(head[3])
            print(f"  CRC-Fehler, Versuch {attempt + 2}")
            self.sync()
        raise RuntimeError("Aufnahme wiederholt fehlerhaft")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("port", nargs="?", default="/dev/ttyUSB0")
    ap.add_argument("--baud", type=int, default=460800)
    ap.add_argument("--notiz", default="")
    ap.add_argument("--ab", action="store_true", help="Vorher/nachher-Vergleich statt Messreihe")
    ap.add_argument("--freq", type=int, default=2455, help="Mitte für --ab (nicht genau auf das Signal legen)")
    ap.add_argument("--rate", type=int, default=0, choices=(0, 1), help="0 = 80 MS/s, 1 = 40 MS/s")
    ap.add_argument("--gain", type=int, default=52)
    ap.add_argument("--anzahl", type=int, default=40)
    ap.add_argument("--gainsweep", action="store_true", help="Verstärkungsreihe an einem ruhigen Sender")
    a = ap.parse_args()
    if a.gainsweep:
        f = a.freq if a.freq != 2455 else 1890
        plan = [(f"g{g:02d}", f, 1, "auto", g, 4) for g in range(0, 81, 4)]
    elif a.ab:
        flt = "67MHz" if a.rate == 0 else "38MHz"
        plan = [("A_ruhe", a.freq, a.rate, flt, a.gain, a.anzahl), ("B_aktiv", a.freq, a.rate, flt, a.gain, a.anzahl)]
    else:
        plan = PLAN
    p = Petze(a.port, a.baud)
    meta = {"info": p.cmd("INFO"), "version": p.cmd("VERSION?"), "limits": p.cmd("LIMITS?"),
            "notiz": a.notiz, "zeit": time.strftime("%Y-%m-%d %H:%M:%S"), "format": "CAP20 (I, -Q), 10 Bit, LSB zuerst",
            "aufnahmen": []}
    out = time.strftime("petze_messung_%Y%m%d_%H%M%S.zip")
    total = sum(x[5] for x in plan)
    done = 0
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for name, mhz, rate, flt, gain, count in plan:
            if a.ab:
                print()
                input("Phase A: Gerät NICHT benutzen, dann Enter ... " if name.startswith("A")
                      else "Phase B: Gerät jetzt laufend benutzen (Tasten drücken), dann Enter ... ")
                p.sync()
            p.cmd(FILTER[flt])
            p.cmd(f"GAIN MANUAL {gain}")
            p.cmd(f"FREQ {mhz}")
            for k in range(count):
                data, us = p.capture(N, rate)
                fn = f"{len(meta['aufnahmen']):03d}_{name}_{mhz}_{RATES[rate]}M_{flt}_g{gain}.bin"
                z.writestr(fn, data)
                meta["aufnahmen"].append({"datei": fn, "band": name, "mhz": mhz, "msps": RATES[rate],
                                          "filter": flt, "gain": gain, "samples": N, "us": us,
                                          "t": round(time.time(), 3)})
                done += 1
                print(f"\r{done}/{total}  {name} {mhz} MHz {RATES[rate]} MS/s Filter {flt} V{gain}   ", end="")
        z.writestr("meta.json", json.dumps(meta, indent=1, ensure_ascii=False))
    try:
        p.cmd("LPF AUTO")
        p.s.write(b"RELEASE\n")
    except RuntimeError:
        pass
    print(f"\nFertig: {os.path.abspath(out)}")


if __name__ == "__main__":
    main()

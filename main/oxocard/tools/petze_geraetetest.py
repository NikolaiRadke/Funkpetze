#!/usr/bin/env python3
"""Gerätetest-Messung für die Funkpetze (Oxocard, Firmware ab 3.10c, Auswertung wie 3.11).

Der PC lässt die Petze genau so messen wie beim Gerätetest auf dem Display und speichert jede
einzelne Messung. Zwei Durchgänge mit je drei Abschnitten zu 30 Sekunden:
  1. Gerät EIN - AUS - EIN   (Gerät dabei benutzen, z. B. Video auf dem Handy)
  2. Gegenprobe AUS - AUS - AUS
Das Skript sagt jeweils, wann geschaltet werden soll; bestätigen mit Enter.

Aufruf:  python3 petze_geraetetest.py [/dev/ttyUSB0] --notiz "Handy, WLAN Kanal 11, Video"
Braucht nur pyserial (sudo apt install python3-serial). Dauer etwa 4 Minuten.
Ergebnis: geraetetest_JJJJMMTT_HHMMSS.zip -> bitte an Claude schicken.
"""
import argparse, json, serial, sys, time, zipfile

VIEWS = ("DECT", "2,4 GHz")
PHASE_S = 30
RUNS = (("echt", ("EIN", "AUS", "EIN")), ("gegenprobe", ("AUS", "AUS", "AUS")))


class Petze:
    def __init__(self, port, baud):
        self.s = serial.Serial()
        self.s.port, self.s.baudrate, self.s.timeout = port, baud, 5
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

    def cols(self, view):
        """Eine Messung der Ansicht view: (Grundwert, Verstärkung, 240 Spaltenwerte in 0,5 dB)."""
        for attempt in range(3):
            self.s.write(f"OXOCOLS {view}\n".encode())
            p = self.s.readline().decode(errors="replace").split()
            if len(p) == 5 and p[0] == "COLS" and int(p[1]) == view and len(p[4]) == 480:
                return int(p[2], 16), int(p[3]), list(bytes.fromhex(p[4]))
            if p and p[0] == "ERR" and "command" in " ".join(p):
                sys.exit("Firmware kennt OXOCOLS nicht: bitte Version 3.10c oder neuer flashen")
            self.sync()
        raise RuntimeError("Messung wiederholt fehlerhaft")


def record(petze, seconds, label):
    frames, t0, view = [], time.time(), 0
    while time.time() - t0 < seconds:
        floor, gain, cols = petze.cols(view)
        frames.append({"t": round(time.time() - t0, 3), "view": view, "floor": floor, "gain": gain,
                       "cols": cols})
        view = (view + 1) % len(VIEWS)
        left = int(seconds - (time.time() - t0))
        print(f"\r  {label}: noch {max(left, 0):2d} s, {len(frames)} Messungen ", end="", flush=True)
    print()
    return frames


def verdict(phases):
    """Auswertung wie Firmware 3.11: kanalbreite Fenster (WLAN 20 MHz, DECT 1,7 MHz, alle 3 Spalten),
    je Stichprobe belegt, wenn darin irgendwo >= 30 dB über Grund. Fund, wenn der kleinere der
    beiden z-Werte (an1 gegen aus, an2 gegen aus) mindestens 3,0 ist."""
    import math
    def z(ha, na, hb, nb):
        if not na or not nb:
            return 0.0
        pa, pb, pp = ha / na, hb / nb, (ha + hb) / (na + nb)
        return (pa - pb) / math.sqrt(max(pp * (1 - pp) * (1 / na + 1 / nb), 1e-6))
    best = (-99.0, 0, 0)
    for v in range(len(VIEWS)):
        width = 20000 if v == 1 else 1728
        lo, hi = (2400000, 2484000) if v == 1 else (1879000, 1901000)
        w = max(1, width // ((hi - lo) // 240))
        starts = range(0, min((240 - w) // 3 + 1, 80) * 3, 3)
        hits, ns = [], []
        for ph in phases:
            fr = [f for f in ph if f["view"] == v]
            ns.append(len(fr))
            hits.append([sum(1 for f in fr if max(c - f["floor"] for c in f["cols"][s:s + w]) >= 60)
                         for s in starts])
        for i, s0 in enumerate(starts):
            zz = min(z(hits[0][i], ns[0], hits[1][i], ns[1]), z(hits[2][i], ns[2], hits[1][i], ns[1]))
            if zz > best[0]:
                best = (zz, v, s0 + w // 2)
    zz, v, x = best
    mhz = (2400 + (x + 0.5) * 84 / 240) if v == 1 else (1879 + (x + 0.5) * 22 / 240)
    return zz >= 3.0, f"{VIEWS[v]} um {mhz:.0f} MHz, Wert {zz:.1f}, Fund ab 3,0"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("port", nargs="?", default="/dev/ttyUSB0")
    ap.add_argument("--baud", type=int, default=460800)
    ap.add_argument("--notiz", default="")
    ap.add_argument("--sekunden", type=int, default=PHASE_S, help="Dauer je Abschnitt")
    a = ap.parse_args()

    petze = Petze(a.port, a.baud)
    petze.cols(0)  # prüft die Firmware
    print("Petze direkt neben das Gerät legen und nicht mehr bewegen.\n")
    result = {"notiz": a.notiz, "start": time.strftime("%Y-%m-%d %H:%M:%S"), "views": VIEWS,
              "sekunden": a.sekunden, "runs": []}
    for name, states in RUNS:
        print(f"Durchgang '{name}': {' - '.join(states)}")
        phases = []
        for i, st in enumerate(states):
            input(f"  Abschnitt {i + 1}/3: Gerät {st} (und benutzen, wenn EIN), dann Enter ")
            phases.append(record(petze, a.sekunden, f"Gerät {st}"))
        found, info = verdict(phases)
        print(f"  Auswertung wie Firmware 3.11: {'FUNKT' if found else 'kein Unterschied'} ({info})\n")
        result["runs"].append({"name": name, "states": states, "phases": phases})

    fn = time.strftime("geraetetest_%Y%m%d_%H%M%S.zip")
    with zipfile.ZipFile(fn, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("messung.json", json.dumps(result))
    print(f"Gespeichert: {fn}  -> bitte an Claude schicken")


if __name__ == "__main__":
    main()

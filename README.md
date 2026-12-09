![Funkpetze](https://www.nikolairadke.de/aiduino/funkpetze_banner.png)

# Funkpetze

**A radio snitch for the Oxocard Connect: does this device transmit and where is the transmitter?**

Funkpetze turns the ESP32 in an [Oxocard Connect](https://oxocard.ch) into a small radio detector, with no
extra hardware. It builds on [ESP-SDR](https://github.com/ESPARGOS/esp-sdr), which uses an undocumented debug
path of the ESP32's own Wi-Fi/Bluetooth receiver to capture raw I/Q samples. Funkpetze adds its own display
interface on top, so everything runs on the Oxocard itself, without a PC.
  
🆕 What's new?  
* **08.12.2026** Release **V1.3**: device types and time nearby for trackers, manufacturer names for Bluetooth and Wi-Fi, mobile phone pages up to 2570 MHz and a device test that also covers 2484–2500 MHz.
      -- More news? Check the [newsblog](https://github.com/NikolaiRadke/Funkpetze/blob/main/NEWS.md).  
  
## What it does

| | |
|---|---|
| **Spectrum** | DECT (1879–1901 MHz) and the whole 2.4 GHz band (2400–2484 MHz) with a waterfall |
| **Locate** | Pick a peak and follow its level, like a metal detector |
| **Bluetooth** | List of BLE devices, with an alarm for trackers that are separated from their owner (AirTag & co.) |
| **Bluetooth locate** | Distance level and "warmer/colder" for one device |
| **Wi-Fi** | Networks nearby with channel and signal; locate one network the same way |
| **Mobile phones** | Shows phones transmitting nearby on LTE bands 1 and 7 (view only); the band 7 page also covers 2484–2500 MHz above Wi-Fi |
| **Device test** | Switch a device on, off and on again: Funkpetze tells you whether it transmits |

The interface is available in English, German, French, Italian and Spanish.

## Hardware

Only an **Oxocard Connect** (ESP32-PICO-V3, 240 × 240 display, joystick, USB). Nothing to solder, no add-ons.

## Flashing

Download `funkpetze-oxocard-1.2.bin` from the [releases](../../releases). It is a complete image and
goes to address **0x0**.

**In the browser** (Chrome, Edge or Firefox with Web Serial):
open [esptool-js](https://espressif.github.io/esptool-js/), connect, set the flash address to `0x0`,
select the file and press *Program*.

You can reinstall the **Oxocard firmware** here:  
[https://oxocard.github.io/oxocard-firmware](https://oxocard.github.io/oxocard-firmware/)  
  
**On the command line:**

    pipx install esptool
    esptool --chip esp32 --port /dev/ttyUSB0 write-flash 0x0 funkpetze-oxocard-1.2.bin

Old distribution packages of esptool (version 2.x) do not recognise the Oxocard's ESP32 revision, so use a
current version. If the display stays dark after flashing, unplug the Oxocard and plug it in again.

## Operation

All pages lie on a circle: **Start → DECT → 2.4 GHz → Bluetooth → Device test → Start**.
Left/right switches pages.

### Start and info

| | |
|---|---|
| <img src="docs/funkpetze/01_start.png" alt="Start" width="360"> | <img src="docs/funkpetze/02_info.png" alt="Info" width="360"> |
| Up/down changes the language, center shows the info page. | Author, project page, free memory. |

The language choice is stored in flash and survives a restart.

### Spectrum: DECT and 2.4 GHz

| | |
|---|---|
| <img src="docs/funkpetze/03_dect_spectrum.png" alt="DECT" width="360"> | <img src="docs/funkpetze/04_24ghz_spectrum.png" alt="2.4 GHz" width="360"> |
| DECT base station (cordless phone) | Wi-Fi channels in the 2.4 GHz band |

The upper part shows the current spectrum with a peak-hold line, the lower part a waterfall over time.
The bottom line names the strongest peak and how far it rises above the noise floor (dB).

- **Up/down:** receiver gain (`G40` in the header). 40 is a good default; higher values overload near strong
  transmitters.
- **Center, long:** overview of both bands.

### Locate a transmitter

| | |
|---|---|
| <img src="docs/funkpetze/05_pick_peak.png" alt="Pick peak" width="360"> | <img src="docs/funkpetze/06_locate.png" alt="Locate" width="360"> |
| Center: a marker jumps to the strongest peak; left/right moves it from peak to peak. | Center again: only this frequency is shown, as a large level bar with a maximum mark. |

Up/down moves the marker from channel to channel (DECT 0–9, Wi-Fi 1–13), with or without a peak. At 2.4 GHz
the strongest Wi-Fi network on that channel is named; for this, Funkpetze scans for Wi-Fi networks for about
two seconds each time the marker appears.

Walk around slowly: the bar grows as you approach the transmitter. Center returns to the spectrum.

### Bluetooth

| | |
|---|---|
| <img src="docs/funkpetze/07_bluetooth_list.png" alt="Bluetooth list" width="360"> | <img src="docs/funkpetze/08_bluetooth_locate.png" alt="Bluetooth locate" width="360"> |
| Devices sorted by alarm, then by signal strength. | Center: select (up/down), center again: locate. |

The bars in front of each device show the distance level. Devices that have been silent for 5 seconds turn
grey and move to the end; after 30 seconds they disappear.

Trackers also show how long they have been heard without a break ("14 min" in the list, "heard for 14 min" when
locating). The count only runs while the Bluetooth page is open and starts again after 30 seconds of silence or
when the tracker changes its address, so it is a lower bound.

**Tracker alarm**

| Color | Meaning |
|---|---|
| **red** | AirTag or Find My accessory **separated from its owner**, or a Google Find Hub tracker in protection mode. This is the case for a tracker that someone has slipped into your bag or car. |
| **yellow** | Tile or Samsung SmartTag. Recognised as a tracker, but their state cannot be read. |
| white | everything else, including AirTags near their owner, iPhones, Macs and headphones |

A tracker only reports "separated" after it has been away from its owner for a while (Apple: about
15 minutes). Neighbours' devices are visible too: in an apartment building, red does not automatically mean
that the tracker is meant for you. Locate it.

**Device type**

A short label on the right of a row says what kind of device it is. Only clearly defined formats count;
nothing is guessed, and no device is hidden because of its type.

| Label | Recognised by |
|---|---|
| **Tracker** | AirTag, Find My accessory, Samsung SmartTag, Google Find Hub tracker, Tile, Chipolo |
| **Sensor** | BTHome v2 (thermometers, door contacts, buttons ...) |
| **Beacon** | iBeacon, Eddystone |

All other devices get no label in the list and show "unknown" when locating. iPhones, Macs and AirPods are not
trackers. Xiaomi devices (MiBeacon) stay "unknown" because their format does not say whether a device is a sensor.

**Names:** a device's own name comes first. Otherwise the list shows the company from the manufacturer data
(Bluetooth SIG company list, about 4000 entries). That is the company that registered the data format, often
the chip maker rather than the device maker: "Nordic" means a device with a Nordic chip.

**Bluetooth locate** shows a distance level instead of a raw number:

| Level | Signal | Rough meaning |
|---|---|---|
| HERE! | from −48 dBm | within reach |
| CLOSE | −60 to −48 dBm | about a metre |
| NEAR | −70 to −60 dBm | a few metres |
| MEDIUM | −85 to −70 dBm | in the room or next door |
| FAR | below −85 dBm | far away or behind walls |

Below it, **warmer/colder** compares the last few seconds with the ones before. That is what helps while
searching. Bluetooth levels jump by 5–10 dB just by turning the device or your body. To find the direction,
hold the Funkpetze against your chest and turn slowly: your body shields about 10 dB, so the signal is weakest
when the transmitter is behind you.

### Wi-Fi

| | |
|---|---|
| <img src="docs/funkpetze/12_wifi_list.png" alt="Wi-Fi list" width="360"> | <img src="docs/funkpetze/13_wifi_locate.png" alt="Wi-Fi locate" width="360"> |
| Networks by signal strength, with channel (`Ch6`). | Center: select (up/down), center again: locate. |

Up/down scrolls the list. The list comes from a passive scan: Funkpetze listens for the beacons every router sends about ten times a
second, 120 ms per channel, and transmits nothing itself. A full sweep over channels 1–13 takes about
1.6 seconds; networks not heard for 15 seconds disappear. While locating, only the channel of the selected
network is scanned, which gives about six readings per second. Unlike locating a peak in the spectrum, this
follows exactly one router, no matter who else uses the channel. The distance levels are the Bluetooth ones;
routers usually transmit stronger, so they tend to read too close. Warmer/colder is not affected.

When locating, the line under the name also shows the manufacturer from the router's address (IEEE OUI lists,
e.g. "AVM"). Guest networks and phone hotspots often use a random address; then no manufacturer is shown.

### Mobile phones: LTE B1 and 2.5 GHz/B7

| | |
|---|---|
| <img src="docs/funkpetze/14_lte_upload.png" alt="LTE upload" width="360"> | <img src="docs/funkpetze/15_lte_flight_mode.png" alt="LTE flight mode" width="360"> |
| Phone uploading next to the Funkpetze (band 7). | Same phone in flight mode. |

Two pages show the frequencies on which phones transmit: **LTE B1** (1920–1980 MHz) and **2.5 GHz/B7**
(LTE B7, 2500–2570 MHz, right of the dashed line). Left of the line, the same page shows 2484–2500 MHz, between
Wi-Fi and LTE: hobby radio modules such as the nRF24L01 can transmit up to 2525 MHz, and some guides recommend
these channels to stay clear of Wi-Fi. A phone uploading data nearby appears as horizontal bars, in flight mode it disappears. This
only works while the network uses one of these two bands; phones often transmit on 800–1800 MHz, which the ESP32
cannot receive. **Silence here proves nothing**, and the device test leaves these pages out. (In the right
picture the yellow line still holds the maximum from before.)

### Device test: "Does this device transmit?"

| | | |
|---|---|---|
| <img src="docs/funkpetze/09_device_test_start.png" alt="Start" width="260"> | <img src="docs/funkpetze/10_device_test_switch_off.png" alt="Switch off" width="260"> | <img src="docs/funkpetze/11_device_test_result.png" alt="Result" width="260"> |

1. Place the Funkpetze **right next to** the device (within 30 cm) and switch the device on. Center.
2. Funkpetze measures and tells you when it has enough data. Switch the device **off**. Center.
3. Switch it **on** again, wait until it is running, center.
4. Result: **TRANSMITS if ON** with the band (DECT, 2.4 GHz or 2.5 GHz), or **no difference**. The test covers DECT, Wi-Fi
   and Bluetooth, not mobile phones (see above). 2.5 GHz means 2484–2500 MHz just above the Wi-Fi band, used by
   radio modules such as the nRF24L01.

Each measurement takes at least 10 seconds; the first one extends itself up to 30 seconds if the device only
transmits now and then. Funkpetze only reports a finding if the signal follows your switching in all three
steps. A neighbour who happens to transmit during one of them does not count.

Tips:

- Switch **only one device** at a time. Funkpetze detects a reaction to your switching, not the device itself.
- **Use the device** while it is on. A phone that only plays a video receives almost all the time and
  transmits very little; a Wi-Fi hotspot or a running camera transmits constantly.
- **Does it transmit in standby?** Use standby for the "on" steps and pull the plug for "off".

## Limits

- **Frequency range:** about 1.84–2.65 GHz. 5 GHz Wi-Fi, sub-GHz radio (433/868 MHz) and most mobile bands
  (GSM, LTE/5G at 700–1800 MHz and 3.6 GHz) are out of reach of the ESP32; of the mobile bands only the
  phone side of bands 1 and 7 is visible.
- **Sampling:** the ESP32 listens in short snapshots, only a small fraction of the time per channel. Devices
  that transmit rarely and briefly can be missed.
- **Strong signals nearby** produce ghost images at other frequencies of the same band, and even in the DECT
  view. That is why the device test names only the band, not an exact frequency.
- **Bluetooth Classic** (audio streaming to speakers and headphones) is not listed. It does show up in the
  2.4 GHz spectrum as short, scattered dots, and the device test detects it.
- **Bluetooth addresses** of phones and computers change about every 15 minutes for privacy. When locating,
  the device may then disappear ("GONE"); select it again. Separated trackers keep their address for about a
  day.
- The distance levels are rough guides; they depend on the transmit power of the device.

**Funkpetze transmits a little.** To learn device names, the Bluetooth page sends short scan requests with a
random address. Everything else is receive-only.

## Using a PC

The ESP-SDR serial protocol remains available. As soon as a PC sends commands, the display shows
"PC connection" and the PC controls the radio; the display returns 5 seconds after the last command. The
Oxocard's USB serial chip (CH341) loses data at the usual 2 Mbaud, so Funkpetze runs at **460800 baud**.
The PC software has to be set to this rate.

## Building from source

Funkpetze is a fork of ESP-SDR. You need ESP-IDF at commit `25fe69f946311abdaf9ad56591f25fedbc20ac98`.

    git submodule update --init
    IDF_COMPONENT_MANAGER=0 idf.py -B build-oxo -DIDF_TARGET=esp32 \
      -DSDKCONFIG=build-oxo/sdkconfig -DSDKCONFIG_DEFAULTS=config/sdkconfig.defaults.oxocard build

Single image for flashing at 0x0:

    cd build-oxo
    esptool --chip esp32 merge-bin -o funkpetze-oxocard.bin --flash-mode dio --flash-size 8MB \
      --flash-freq 40m 0x1000 bootloader/bootloader.bin 0x8000 partition_table/partition-table.bin \
      0x10000 esp_sdr.bin

Where to find things:

| Path | Content |
|---|---|
| `main/oxocard/oxo_ui.c` | User interface, signal processing, locate, device test |
| `main/oxocard/oxo_ble.c` | Bluetooth scan and tracker detection |
| `main/oxocard/oxo_ble_cat.c` | Bluetooth device type (tracker, sensor, beacon); tested by `tests/test_ble_category.py` |
| `main/oxocard/oxo_text.h` | All texts, one column per language |
| `main/oxocard/oxo_lcd.c` | Display driver (ST7789) and fonts |
| `main/oxocard/splash.svg` | Start image; `mksplash.py` turns it into `splash.h` |
| `main/oxocard/tools/` | Measurement scripts used to calibrate the device test |
| `config/sdkconfig.defaults.oxocard` | Build configuration (460800 baud, BLE, memory); the other files in `config/` belong to the ESP-SDR builds for other chips |

Changes to the original ESP-SDR outside `main/oxocard/` are guarded by `CONFIG_ESP_SDR_OXOCARD`.
The original ESP-SDR documentation is in [docs/ESP-SDR-README.md](docs/ESP-SDR-README.md).

### Adding a language

Add a column to every line in `main/oxocard/oxo_text.h`, add the language to the `enum` there and extend
`OXO_STR_ROW` in `oxo_text.c`. One line holds 17 characters in normal text and 8 in large text. The font
contains ASCII, äöüÄÖÜß°, the accented letters of French, Italian and Spanish and ¡¿; other characters must
first be added to `EXTRA` in `main/oxocard/mkfont.py` and `mkfont2.py`.


## 💙 Support Funkpetze

Funkpetze is free and open source. If you like it, a coffee keeps it going:

[![Ko-fi](https://img.shields.io/badge/Ko--fi-Buy%20me%20a%20coffee-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/nikolairadke)
[![GitHub Sponsors](https://img.shields.io/badge/GitHub-Sponsor-DB61A2?logo=github&logoColor=white)](https://github.com/sponsors/NikolaiRadke)

## Credits and license

- **Funkpetze:** Nikolai Radke
- **ESP-SDR:** [ESPARGOS project](https://espargos.net/espsdr/), on which all reception is based.
  Funkpetze is based on ESP-SDR commit `3ab3b65`.
- **Display fonts:** bitmaps generated from DejaVu Sans Mono (DejaVu fonts license)
- **Bluetooth device types:** tracker types from [AirGuard](https://github.com/seemoo-lab/AirGuard) (Apache-2.0),
  BTHome format from [bthome-ble](https://github.com/Bluetooth-Devices/bthome-ble) (MIT), MiBeacon format from
  [xiaomi-ble](https://github.com/Bluetooth-Devices/xiaomi-ble) (Apache-2.0); 16-bit UUIDs and company names from the
  Bluetooth SIG assigned numbers. Only the formats were used, no code; the test packets for BTHome and MiBeacon come from
  the tests of bthome-ble and xiaomi-ble.
- **Wi-Fi manufacturers:** IEEE OUI lists (MA-L, MA-M, MA-S), taken from Wireshark's `epan/manuf-data.c`
  (GPL-2.0-or-later); only the full company names are used, shortened by `tools/mkoui.py`.
- **Start image:** phone icon from Material Icons "call" (Apache-2.0)

Like ESP-SDR, Funkpetze is licensed under the **GNU General Public License, version 3 or later**
(`GPL-3.0-or-later`), see [LICENSE](LICENSE). Third-party code keeps its own license, including the
Apache-2.0 ESP-IDF and ESP-DSP code.

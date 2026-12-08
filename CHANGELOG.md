# Changelog

## 1.3 (08.12.2026)

- New pages LTE B1 and LTE B7: the uplink of the 2100 and 2600 MHz mobile bands shows phones that transmit nearby (view only, not part of the device test, which now says what it covers).
- The LTE B7 page becomes "2.5 GHz/B7" and starts at 2484 MHz, so there is no gap above the 2.4 GHz band any more (nRF24 modules transmit up to 2525 MHz); a dashed line marks 2500 MHz. In pick mode, up/down now steps on freely past the last channel.
- Bluetooth device types: the list and the locate view show whether a device is a tracker (AirTag, Find My accessory, SmartTag, Google Find Hub, Tile, Chipolo), a sensor (BTHome v2) or a beacon (iBeacon, Eddystone); everything else is "unknown" when locating. Nothing is hidden, sorting and alarm colors are unchanged.
- Trackers show how long they have been heard without a break (list and locate view).
- Device test also checks 2484–2500 MHz above the Wi-Fi band (for example nRF24 radio modules); LTE stays out.
- Bluetooth list names the company for about 4000 manufacturer IDs (Bluetooth SIG list) instead of "Company 0A12".
- Wi-Fi locate shows the router's manufacturer from its address (IEEE OUI lists); app partition now 4 MB instead of 1 MB.
- Spectrum locate on 2.4 GHz names the strongest network on the channel and its manufacturer; long names scroll.
- Lists and locate views: a selected name that does not fit scrolls; Bluetooth and Wi-Fi locate use large, bright text throughout.
- Device test: the hint "pull the plug" is gone; switching off is enough (for standby see the README tip).

## 1.2 (06.12.2026)

- Interface also in French, Italian and Spanish (translations not yet checked by native speakers).
- 2.4 GHz pick mode names the strongest Wi-Fi network on the marked channel (a 2-second Wi-Fi scan each time pick mode is entered).
- New Wi-Fi page: nearby networks with channel and signal (passive scan, Funkpetze transmits nothing); one network can be located like a Bluetooth device.
- Pick mode: up/down jumps from channel to channel (DECT 0–9, Wi-Fi 1–13), so any channel can be located, not only peaks.
- Axis ticks under the spectrum are grey; the white ones looked like signals.
- FFT runs on the second core while the first keeps capturing: 2.4 GHz 57 → 49 ms per frame, DECT 43 → 38 ms.
- Bluetooth page: no more "BT starting ..." overlaying the first devices.
- DECT calibration is measured once per tuning and then reloaded: DECT frame time 67 → 43 ms.
- Added French, Italian and Spanish translations.

## 1.1 (05.12.2026)

- Both CPU cores in use: the display is drawn on one core while the other keeps measuring.
- Faster measurement: 2.4 GHz frame time 103 → 57 ms, listening time nearly doubled.
- PSRAM (2 MB) and 8 MB flash of the Oxocard Connect are used.
- DECT is built from two segments (1882/1902 MHz). This removes an artificial noise block that looked like DECT traffic between 1879 and 1895 MHz and improves locating on DECT.
- Fixed: humps in the 2.4 GHz view after visiting the Bluetooth page.
- Calmer footer: the strongest peak is updated at most every 0.5 s.
- Developer page with timing values (Start → Center → Down).

## 1.0 (04.12.2026)

- First release: DECT and 2.4 GHz spectrum with waterfall, picking and locating a peak, Bluetooth list and locating with tracker detection, device test (on/off/on), German and English.
- Start screen with mascot (05.12.2026).

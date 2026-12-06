/* Funkpetze: alle Texte der Oberfläche, je Sprache eine Spalte.
 *
 * Neue Sprache: in LANGS einen Eintrag ergänzen, in jeder X(...)-Zeile eine Spalte anhängen
 * und in oxo_text.c die Tabelle um die Spalte erweitern. Die Schrift kennt ASCII, äöüÄÖÜß und °;
 * andere Zeichen (é, ñ ...) müssen erst in font.h/font2.h (mkfont.py, mkfont2.py).
 * Platz: in normaler Schrift (scale 2) passen 17 Zeichen in eine Zeile, groß (scale 3) 8. */
#pragma once
#include <stdint.h>

enum { L_DE, L_EN, LANGS };
extern uint8_t oxo_lang;

/*  Kennung          Deutsch                  English */
#define OXO_STRINGS(X)                                                \
    X(S_LANG_LABEL,  "Sprache:",              "Language:")            \
    X(S_LANG_NAME,   "Deutsch",               "English")              \
    X(S_INFO,        "Info",                  "Info")                 \
    X(S_BROWSE,      "blättern",              "browse")               \
    X(S_USES_SDR,    "nutzt ESP-SDR",         "uses ESP-SDR")         \
    X(S_RAM_FREE,    "RAM %u kB frei",        "RAM %u kB free")       \
    X(S_PSRAM_FREE,  "PSRAM %u,%u MB frei",   "PSRAM %u.%u MB free")  \
    X(S_NO_PSRAM,    "kein PSRAM",            "no PSRAM")             \
    X(S_BACK,        "Mitte: zurück",         "Center: back")         \
    X(S_GAIN,        "V%d",                   "G%d")                  \
    X(S_SELECT_TAG,  "Wahl",                  "pick")                 \
    X(S_CH_SHORT,    "K",                     "Ch")                   \
    X(S_QUIET,       "ruhig",                 "quiet")                \
    X(S_LOCATE,      "Peilen",                "Locate")               \
    X(S_OVERVIEW,    "Übersicht",             "Overview")             \
    X(S_PC_TITLE,    "PC-Verbindung",         "PC connection")        \
    X(S_PC_1,        "PC steuert",            "The PC controls")      \
    X(S_PC_2,        "das Funkteil",          "the radio")            \
    X(S_PC_3,        "Anzeige kommt",         "Display returns")      \
    X(S_PC_4,        "nach 5 s zurück",       "after 5 s")            \
    X(S_ST_HERE,     "HIER!",                 "HERE!")                \
    X(S_ST_VNEAR,    "SEHR NAH",              "CLOSE")                \
    X(S_ST_NEAR,     "NAH",                   "NEAR")                 \
    X(S_ST_MID,      "MITTEL",                "MEDIUM")               \
    X(S_ST_FAR,      "FERN",                  "FAR")                  \
    X(S_SCANNING,    "suche ...",             "scanning ...")         \
    X(S_BT_LOCATE,   "Mitte: peilen",         "Center: locate")       \
    X(S_BT_RED,      "rot: getrennt!",        "red: separated!")      \
    X(S_BT_YELLOW,   "gelb: Tracker",         "yellow: tracker")      \
    X(S_BT_SELECT,   "Mitte: auswählen",      "Center: select")       \
    X(S_WIFI,        "WLAN",                  "Wi-Fi")                \
    X(S_HIDDEN,      "(verborgen)",           "(hidden)")             \
    X(S_WIFI_LOCK,   "Peilen WLAN",           "Locate Wi-Fi")         \
    X(S_WIFI_SCAN,   "suche Netze ...",       "scanning Wi-Fi ...")   \
    X(S_BT_LOCK,     "Peilen BT",             "Locate BT")            \
    X(S_UNKNOWN,     "unbekannt",             "unknown")              \
    X(S_NO_SIGNAL,   "kein Signal",           "no signal")            \
    X(S_WARMER,      "wärmer",                "warmer")               \
    X(S_COLDER,      "kälter",                "colder")               \
    X(S_STEADY,      "gleich",                "steady")               \
    X(S_GONE,        "WEG",                   "GONE")                 \
    X(S_TEST,        "Gerätetest",            "Device test")          \
    X(S_T_PLACE_1,   "Petze direkt",          "Place the Petze")      \
    X(S_T_PLACE_2,   "neben das Gerät",       "right next to")        \
    X(S_T_PLACE_3,   "legen.",                "the device.")          \
    X(S_T_ON_1,      "Gerät EIN-",            "Switch the")           \
    X(S_T_ON_2,      "schalten.",             "device ON.")           \
    X(S_T_MEASURE,   "Mitte: messen",         "Center: measure")      \
    X(S_T_STEP1,     "1/3  Gerät EIN",        "1/3  device ON")       \
    X(S_T_STEP2,     "2/3  Gerät AUS",        "2/3  device OFF")      \
    X(S_T_STEP3,     "3/3  Gerät EIN",        "3/3  device ON")       \
    X(S_T_BUSY,      "messe",                 "scanning")             \
    X(S_T_LEFT,      "noch %d s",             "%d s left")            \
    X(S_T_WAIT,      "bitte warten",          "please wait")          \
    X(S_T_CANCEL,    "lang: abbrechen",       "long: cancel")         \
    X(S_T_ENOUGH,    "Genug gemessen.",       "Enough data.")         \
    X(S_T_NOW,       "Jetzt Gerät",           "Now switch it")        \
    X(S_T_OFF,       "AUS",                   "OFF")                  \
    X(S_T_PLUG,      "(Stecker ziehen)",      "(pull the plug)")      \
    X(S_T_IS_OFF,    "Mitte: ist aus",        "Center: it's off")     \
    X(S_T_ALMOST,    "Fast fertig.",          "Almost done.")         \
    X(S_T_AGAIN,     "Gerät wieder",          "Switch it back")       \
    X(S_T_ON,        "EIN",                   "ON")                   \
    X(S_T_UNTIL_1,   "Warten, bis es",        "Wait until it")        \
    X(S_T_UNTIL_2,   "läuft, dann:",          "runs, then:")          \
    X(S_T_RUNS,      "Mitte: läuft",          "Center: running")      \
    X(S_T_FOUND,     "FUNKT, wenn EIN",       "TRANSMITS if ON")      \
    X(S_T_HINT_D1,   "Schnurlos-",            "Cordless phone")       \
    X(S_T_HINT_D2,   "telefon o. Ä.",         "or similar")           \
    X(S_T_HINT_W1,   "WLAN, Bluetooth",       "WiFi, Bluetooth")      \
    X(S_T_HINT_W2,   "o. Ä.",                 "or similar")           \
    X(S_T_ALSO,      "auch: %s",              "also: %s")             \
    X(S_T_NONE_1,    "kein",                  "no")                   \
    X(S_T_NONE_2,    "Unterschied",           "difference")           \
    X(S_T_RARE_1,    "Seltene Funker",        "Rare senders")         \
    X(S_T_RARE_2,    "evtl. übersehen",       "may be missed")        \
    X(S_T_NEW,       "Mitte: neu",            "Center: again")        \
    X(S_BLE_APPLE,   "Apple-Gerät",           "Apple device")         \
    X(S_BLE_COMPANY, "Firma %04X",            "Company %04X")         \
    X(S_BLE_NOSCAN,  "Scan geht nicht",       "Scan failed")     \
    X(S_BLE_NOBT,    "BT geht nicht",         "BT failed")   \

#define OXO_STR_ENUM(id, de, en) id,
enum { OXO_STRINGS(OXO_STR_ENUM) S_COUNT };

const char *oxo_tr(int id);
#define TR(id) oxo_tr(id)

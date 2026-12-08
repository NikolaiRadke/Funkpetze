/* Funkpetze: alle Texte der Oberfläche, je Sprache eine Spalte.
 *
 * Neue Sprache: in der enum einen Eintrag ergänzen, in jeder X(...)-Zeile eine Spalte anhängen
 * und in oxo_text.c OXO_STR_ROW erweitern. Die Schrift kennt ASCII, äöüÄÖÜß°, die Akzente für
 * Französisch, Italienisch, Spanisch und ¡¿; weitere Zeichen erst in mkfont.py/mkfont2.py.
 * Platz: in normaler Schrift (scale 2) passen 17 Zeichen in eine Zeile, groß (scale 3) 8. */
#pragma once
#include <stdint.h>

enum { L_DE, L_EN, L_FR, L_IT, L_ES, LANGS };
extern uint8_t oxo_lang;

/*  Kennung          Deutsch / English / Français / Italiano / Español */
#define OXO_STRINGS(X) \
    X(S_LANG_LABEL,  "Sprache:",             "Language:",          "Langue:",            "Lingua:",            "Idioma:") \
    X(S_LANG_NAME,   "Deutsch",              "English",            "Français",           "Italiano",           "Español") \
    X(S_INFO,        "Info",                 "Info",               "Info",               "Info",               "Info") \
    X(S_BROWSE,      "blättern",             "browse",             "défiler",            "sfoglia",            "navegar") \
    X(S_USES_SDR,    "nutzt ESP-SDR",        "uses ESP-SDR",       "utilise ESP-SDR",    "usa ESP-SDR",        "usa ESP-SDR") \
    X(S_RAM_FREE,    "RAM %u kB frei",       "RAM %u kB free",     "RAM libre %u ko",    "RAM libera %u kB",   "RAM libre %u kB") \
    X(S_PSRAM_FREE,  "PSRAM %u,%u MB frei",  "PSRAM %u.%u MB free","PSRAM %u,%u Mo",     "PSRAM %u,%u MB",     "PSRAM %u,%u MB") \
    X(S_NO_PSRAM,    "kein PSRAM",           "no PSRAM",           "pas de PSRAM",       "nessuna PSRAM",      "sin PSRAM") \
    X(S_BACK,        "Mitte: zurück",        "Center: back",       "Centre: retour",     "Centro: torna",      "Centro: volver") \
    X(S_GAIN,        "V%d",                  "G%d",                "G%d",                "G%d",                "G%d") \
    X(S_SELECT_TAG,  "Wahl",                 "pick",               "choix",              "mira",               "marca") \
    X(S_CH_SHORT,    "K",                    "Ch",                 "Ca",                 "Ca",                 "Ca") \
    X(S_QUIET,       "ruhig",                "quiet",              "calme",              "calmo",              "tranquilo") \
    X(S_LOCATE,      "Peilen",               "Locate",             "Localiser",          "Localizza",          "Localizar") \
    X(S_OVERVIEW,    "Übersicht",            "Overview",           "Aperçu",             "Panoramica",         "Resumen") \
    X(S_PC_TITLE,    "PC-Verbindung",        "PC connection",      "Connexion PC",       "Connessione PC",     "Conexión PC") \
    X(S_PC_1,        "PC steuert",           "The PC controls",    "Le PC pilote",       "Il PC controlla",    "El PC controla") \
    X(S_PC_2,        "das Funkteil",         "the radio",          "la radio",           "la radio",           "la radio") \
    X(S_PC_3,        "Anzeige kommt",        "Display returns",    "Retour affichage",   "Il display torna",   "La pantalla") \
    X(S_PC_4,        "nach 5 s zurück",      "after 5 s",          "après 5 s",          "dopo 5 s",           "vuelve en 5 s") \
    X(S_ST_HERE,     "HIER!",                "HERE!",              "ICI !",              "QUI!",               "¡AQUÍ!") \
    X(S_ST_VNEAR,    "SEHR NAH",             "CLOSE",              "À CÔTÉ",             "ACCANTO",            "AL LADO") \
    X(S_ST_NEAR,     "NAH",                  "NEAR",               "PROCHE",             "VICINO",             "CERCA") \
    X(S_ST_MID,      "MITTEL",               "MEDIUM",             "MOYEN",              "MEDIO",              "MEDIO") \
    X(S_ST_FAR,      "FERN",                 "FAR",                "LOIN",               "LONTANO",            "LEJOS") \
    X(S_SCANNING,    "suche ...",            "scanning ...",       "recherche ...",      "ricerca ...",        "buscando ...") \
    X(S_BT_LOCATE,   "Mitte: peilen",        "Center: locate",     "Centre: localiser",  "Centro: localizza",  "Centro: localizar") \
    X(S_BT_RED,      "rot: getrennt!",       "red: separated!",    "rouge: séparé!",     "rosso: separato!",   "rojo: ¡separado!") \
    X(S_BT_YELLOW,   "gelb: Tracker",        "yellow: tracker",    "jaune: traceur",     "giallo: tracker",    "amarillo: tracker") \
    X(S_BT_SELECT,   "Mitte: auswählen",     "Center: select",     "Centre: choisir",    "Centro: scegli",     "Centro: elegir") \
    X(S_WIFI,        "WLAN",                 "Wi-Fi",              "Wi-Fi",              "Wi-Fi",              "Wi-Fi") \
    X(S_HIDDEN,      "(verborgen)",          "(hidden)",           "(masqué)",           "(nascosta)",         "(oculta)") \
    X(S_WIFI_LOCK,   "Peilen WLAN",          "Locate Wi-Fi",       "Localiser Wi-Fi",    "Localizza Wi-Fi",    "Localizar Wi-Fi") \
    X(S_WIFI_SCAN,   "suche Netze ...",      "scanning Wi-Fi",     "recherche réseaux",  "cerco reti ...",     "buscando redes") \
    X(S_BT_LOCK,     "Peilen BT",            "Locate BT",          "Localiser BT",       "Localizza BT",       "Localizar BT") \
    X(S_UNKNOWN,     "unbekannt",            "unknown",            "inconnu",            "sconosciuto",        "desconocido") \
    X(S_BT_SINCE,    "empfangen seit %s",    "heard for %s",       "capté depuis %s",    "ricevuto da %s",     "recibido desde hace %s") \
    X(S_NO_SIGNAL,   "kein Signal",          "no signal",          "pas de signal",      "nessun segnale",     "sin señal") \
    X(S_WARMER,      "wärmer",               "warmer",             "plus chaud",         "più caldo",          "más caliente") \
    X(S_COLDER,      "kälter",               "colder",             "plus froid",         "più freddo",         "más frío") \
    X(S_STEADY,      "gleich",               "steady",             "stable",             "stabile",            "estable") \
    X(S_GONE,        "WEG",                  "GONE",               "DISPARU",            "SPARITO",            "NO ESTÁ") \
    X(S_TEST,        "Gerätetest",           "Device test",        "Test appareil",      "Test dispositivo",   "Test de aparato") \
    X(S_T_PLACE_1,   "Petze direkt",         "Place the Petze",    "Posez la Petze",     "Metti la Petze",     "Coloque la Petze") \
    X(S_T_PLACE_2,   "neben das Gerät",      "right next to",      "juste à côté de",    "accanto",            "junto al") \
    X(S_T_PLACE_3,   "legen.",               "the device.",        "l'appareil.",        "all'apparecchio.",   "aparato.") \
    X(S_T_ON_1,      "Gerät EIN-",           "Switch the",         "Allumez",            "Accendi",            "Encienda el") \
    X(S_T_ON_2,      "schalten.",            "device ON.",         "l'appareil.",        "l'apparecchio.",     "aparato.") \
    X(S_T_MEASURE,   "Mitte: messen",        "Center: measure",    "Centre: mesurer",    "Centro: misura",     "Centro: medir") \
    X(S_T_BANDS,     "prüft DECT, WLAN, Bluetooth", "tests DECT, Wi-Fi, Bluetooth", "teste DECT, Wi-Fi, Bluetooth", "prova DECT, Wi-Fi, Bluetooth", "prueba DECT, Wi-Fi, Bluetooth") \
    X(S_T_STEP1,     "1/3  Gerät EIN",       "1/3  device ON",     "1/3  allumé",        "1/3  acceso",        "1/3  encendido") \
    X(S_T_STEP2,     "2/3  Gerät AUS",       "2/3  device OFF",    "2/3  éteint",        "2/3  spento",        "2/3  apagado") \
    X(S_T_STEP3,     "3/3  Gerät EIN",       "3/3  device ON",     "3/3  allumé",        "3/3  acceso",        "3/3  encendido") \
    X(S_T_BUSY,      "messe",                "scanning",           "mesure",             "misura",             "midiendo") \
    X(S_T_LEFT,      "noch %d s",            "%d s left",          "encore %d s",        "ancora %d s",        "faltan %d s") \
    X(S_T_WAIT,      "bitte warten",         "please wait",        "patientez",          "attendere",          "espere") \
    X(S_T_CANCEL,    "lang: abbrechen",      "long: cancel",       "long: annuler",      "lungo: annulla",     "largo: cancelar") \
    X(S_T_ENOUGH,    "Genug gemessen.",      "Enough data.",       "Assez mesuré.",      "Basta così.",        "Suficiente.") \
    X(S_T_NOW,       "Jetzt Gerät",          "Now switch it",      "Maintenant",         "Adesso",             "Ahora") \
    X(S_T_OFF,       "AUS",                  "OFF",                "ÉTEINDRE",           "SPEGNERE",           "APAGAR") \
    X(S_T_IS_OFF,    "Mitte: ist aus",       "Center: it's off",   "Centre: éteint",     "Centro: spento",     "Centro: apagado") \
    X(S_T_ALMOST,    "Fast fertig.",         "Almost done.",       "Presque fini.",      "Quasi finito.",      "Casi listo.") \
    X(S_T_AGAIN,     "Gerät wieder",         "Switch it back",     "Ensuite",            "Di nuovo",           "Vuelva a") \
    X(S_T_ON,        "EIN",                  "ON",                 "RALLUMER",           "ACCENDI",            "ENCENDER") \
    X(S_T_UNTIL_1,   "Warten, bis es",       "Wait until it",      "Attendre qu'il",     "Aspetta che sia",    "Espere a que") \
    X(S_T_UNTIL_2,   "läuft, dann:",         "runs, then:",        "tourne, puis:",      "avviato, poi:",      "funcione, luego:") \
    X(S_T_RUNS,      "Mitte: läuft",         "Center: running",    "Centre: ça tourne",  "Centro: avviato",    "Centro: funciona") \
    X(S_T_FOUND,     "FUNKT, wenn EIN",      "TRANSMITS if ON",    "ÉMET si ALLUMÉ",     "TRASMETTE: ACCESO",  "EMITE ENCENDIDO") \
    X(S_T_HINT_D1,   "Schnurlos-",           "Cordless phone",     "Téléphone sans",     "Telefono cordless",  "Teléfono sin") \
    X(S_T_HINT_D2,   "telefon o. Ä.",        "or similar",         "fil ou autre",       "o simile",           "cable o similar") \
    X(S_T_HINT_W1,   "WLAN, Bluetooth",      "WiFi, Bluetooth",    "Wi-Fi, Bluetooth",   "Wi-Fi, Bluetooth",   "Wi-Fi, Bluetooth") \
    X(S_T_HINT_W2,   "o. Ä.",                "or similar",         "ou autre",           "o simile",           "o similar") \
    X(S_T_HINT_N1,   "Funkmodul über",       "Radio module",       "Module radio",       "Modulo radio",       "Módulo de radio") \
    X(S_T_HINT_N2,   "dem WLAN-Band",        "above Wi-Fi",        "hors bande Wi-Fi",   "sopra il Wi-Fi",     "sobre el Wi-Fi") \
    X(S_T_ALSO,      "auch: %s",             "also: %s",           "aussi: %s",          "anche: %s",          "también: %s") \
    X(S_T_NONE_1,    "kein",                 "no",                 "aucune",             "nessuna",            "sin") \
    X(S_T_NONE_2,    "Unterschied",          "difference",         "différence",         "differenza",         "diferencia") \
    X(S_T_RARE_1,    "Seltene Funker",       "Rare senders",       "Émetteurs rares",    "Trasmettitori",      "Emisores raros") \
    X(S_T_RARE_2,    "evtl. übersehen",      "may be missed",      "peut-être ratés",    "rari: forse persi",  "quizá no vistos") \
    X(S_T_NEW,       "Mitte: neu",           "Center: again",      "Centre: nouveau",    "Centro: di nuovo",   "Centro: otra vez") \
    X(S_BLE_APPLE,   "Apple-Gerät",          "Apple device",       "Appareil Apple",     "Dispositivo Apple",  "Equipo Apple") \
    X(S_BLE_COMPANY, "Firma %04X",           "Company %04X",       "Société %04X",       "Azienda %04X",       "Empresa %04X") \
    X(S_BLE_NOSCAN,  "Scan geht nicht",      "Scan failed",        "Scan impossible",    "Scansione fallita",  "Escaneo fallido") \
    X(S_BLE_NOBT,    "BT geht nicht",        "BT failed",          "BT indisponible",    "BT non attivo",      "BT no funciona") \
    X(S_CAT_TRACKER, "Tracker",              "Tracker",            "Traceur",            "Tracker",            "Tracker") \
    X(S_CAT_SENSOR,  "Sensor",               "Sensor",             "Capteur",            "Sensore",            "Sensor") \
    X(S_CAT_BEACON,  "Beacon",               "Beacon",             "Balise",             "Beacon",             "Baliza") \

#define OXO_STR_ENUM(id, ...) id,
enum { OXO_STRINGS(OXO_STR_ENUM) S_COUNT };

const char *oxo_tr(int id);
#define TR(id) oxo_tr(id)

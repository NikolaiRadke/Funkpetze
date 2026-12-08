/* Funkpetze: Texttabelle (siehe oxo_text.h) */
#include "oxo_text.h"

uint8_t oxo_lang = L_DE;

#define OXO_STR_ROW(id, de, en, fr, it, es) {de, en, fr, it, es},
static const char *const table[S_COUNT][LANGS] = {OXO_STRINGS(OXO_STR_ROW)};

const char *oxo_tr(int id) {
    if (id < 0 || id >= S_COUNT) return "?";
    return table[id][oxo_lang < LANGS ? oxo_lang : L_DE];
}

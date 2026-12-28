#include "menus/words.h"

#define NW_WORD_TEXTS(id, ...) { __VA_ARGS__ },
static const char *const nw_words[NW_WORD_COUNT][NW_WORD_LANGUAGES] = { NW_WORDS(NW_WORD_TEXTS) };
#undef NW_WORD_TEXTS

static const char *(*nw_words_overlay)(int word, const char *text);

void nw_words_translate(const char *(*translate)(int word, const char *text))
{
    nw_words_overlay = translate;
}

const char *nw_words_text(const char *text, int language)
{
    return language == 0 && nw_words_overlay ? nw_words_overlay(-1, text) : text;
}

const char *nw_word(NwWord w, int language)
{
    if ((unsigned)w >= NW_WORD_COUNT || (unsigned)language >= NW_WORD_LANGUAGES) {
        return "";
    }
    const char *text = nw_words[w][language];
    return language == 0 && nw_words_overlay ? nw_words_overlay(w, text) : text;
}

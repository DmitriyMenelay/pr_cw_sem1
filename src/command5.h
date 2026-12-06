#pragma once
#include "read_text.h"

typedef struct word {
    wchar_t *start;
    wchar_t *end;
} word_t;

typedef struct words {
    word_t *word;
    size_t capacity;
    size_t count;
} words_t;

void command5(sentence_t *sent, text_t *text);

words_t *word_list(wchar_t *str);

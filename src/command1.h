#pragma once
#define WORD_STEP 5
#include "read_text.h"

typedef struct upper_word {
    wchar_t *str;
    int num_sent;
} word_upper_t;

int print_upper_word(const wchar_t *str, int cnt, int flag);
void command1(text_t *text);

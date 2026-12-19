#pragma once
#include "read_sentence.h"
#define SENT_STEP 5

typedef struct text {
    sentence_t **text;
    int count_sentence;
    int size; // size of allocated memory for text
} text_t;

text_t *read_text();

#pragma once
#include "read_sentence.h"
#define SENT_STEP 5

typedef struct text {
    sentence_t** text;
    int count_sentence;
    int size; //размер выделенной памяти под текст
} text_t;

text_t * read_text();

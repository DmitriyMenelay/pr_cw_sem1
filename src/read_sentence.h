#pragma once
#include <stdlib.h>
#define SIZE_STEP 40
#include <wchar.h>

typedef struct sentence {
    wchar_t *str;
    size_t size;
    int is_end;
    size_t sent_num;
} sentence_t;

sentence_t *read_sentence();

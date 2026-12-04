#pragma once
#include "read_text.h"

typedef struct frequency_of_numbers {
    int number;
    size_t freq;
} rate_t;

void read_freq(text_t* text, rate_t* rate);

void command4(text_t* text);

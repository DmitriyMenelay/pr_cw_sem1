#pragma once
#include "read_text.h"

void read_freq(text_t *text, int *nums);

void command4(text_t *text);

size_t count_digit(int n);

size_t new_len(wchar_t *str, int *nums);

wchar_t *build_new(wchar_t *old_str, int *nums);

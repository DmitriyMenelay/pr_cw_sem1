#pragma once
#include "read_text.h"

void free_sent(sentence_t *sent);
void free_data(sentence_t **data, int sent_cnt);
void free_text(text_t *text);

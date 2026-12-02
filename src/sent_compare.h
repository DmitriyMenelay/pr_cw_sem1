#pragma once
#include "read_sentence.h"
#include "read_text.h"

int is_sent_equal(sentence_t* sent1, sentence_t* sent2);

text_t* remove_duplicates(text_t* text);

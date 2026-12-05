#pragma once
#include "read_sentence.h"
#include "read_text.h"

int is_sent_equal(sentence_t *sent1, sentence_t *sent2);

text_t *remove_duplicates(text_t *text);

int is_word_equal(wchar_t *word1, wchar_t *word2);

wchar_t **remove_duplicates_word(sentence_t* sent);

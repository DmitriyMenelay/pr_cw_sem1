#pragma once
#include "command5.h"
#include "read_sentence.h"
#include "read_text.h"

int is_sent_equal(sentence_t *sent1, sentence_t *sent2);

text_t *remove_duplicates(text_t *text);

int is_word_equal(word_t *word1, word_t *word2);

void remove_duplicates_word(words_t *words);

#include "sent_compare.h"
#include "free_mem.h"
#include "read_sentence.h"
#include "read_text.h"
#include <string.h>
#include <wctype.h>

int is_sent_equal(sentence_t *sent1, sentence_t *sent2)
{
    wchar_t *str1 = sent1->str;
    wchar_t *str2 = sent2->str;
    if (wcslen(str1) == wcslen(str2)) {
        for (size_t i = 0; i < wcslen(str1); i++) {
            if ((towlower(str1[i]) != towlower(str2[i])))
                return 0;
        }
    } else
        return 0;
    return 1;
}

text_t *remove_duplicates(text_t *text)
{
    int cnt = text->count_sentence;
    for (int i = 0; i < cnt; i++) {
        for (int j = i + 1; j < cnt; j++) {
            if (is_sent_equal(text->text[i], text->text[j])) {
                free_sent(text->text[j]);
                memmove(&(text->text[j]), &(text->text[j + 1]), sizeof(sentence_t *) * (cnt - j - 1));
                cnt--;
                j--;
            }
        }
    }
    text->count_sentence = cnt;
    return text;
}

int is_word_equal(word_t *word1, word_t *word2)
{
    if (word1->end - word1->start == word2->end - word2->start) {
        for (size_t i = 0; i < (size_t)(word1->end - word1->start); i++) {
            if (towlower(*(word1->start + i)) != towlower(*(word2->start + i))) {
                return 0;
            }
        }
    } else
        return 0;
    return 1;
}

void remove_duplicates_word(words_t *words)
{
    for (size_t i = 0; i < words->count; i++) {
        for (size_t j = i + 1; j < words->count; j++) {
            if (is_word_equal(&(words->word[i]), &(words->word[j]))) {
                memmove(&(words->word[j]), &(words->word[j + 1]), sizeof(word_t) * (words->count - j - 1));
                (words->count)--;
                j--;
            }
        }
    }
}

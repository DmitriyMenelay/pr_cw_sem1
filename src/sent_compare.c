#include "sent_compare.h"
#include "free_mem.h"
#include "read_sentence.h"
#include "read_text.h"
#include <string.h>
#include <wctype.h>
#include "command5.h"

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

int is_word_equal(wchar_t *word1, wchar_t *word2)
{
    if (wcslen(str1) == wcslen(str2)) {
        for (size_t i = 0; i < wcslen(str1); i++) {
            if ((towlower(str1[i]) != towlower(str2[i])))
                return 0;
        }
    } else
        return 0;
    return 1;
}

wchar_t **remove_duplicates_word(sentence_t* sent)
{
    wchar_t* str = sent->str;
    int i = 0;
    wchar_t** list = word_list(sent);
    size_t count_words = sizeof(**list) / sizeof(sent->size);
    for(i; i < count_words; i++) {
        int j = 0;
        for(j; j<count_words; j++) {
            if(is_word_equal(list[i], list[j])) {
                free(list[j]);
                wmemmove(&(list[i], &(list[j]), count_words - j- 1));
            }
        }
    }
    return list;            
}

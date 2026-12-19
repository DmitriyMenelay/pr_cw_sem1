#include "command9.h"
#include "command2.h"

int compare_sent(const void *str1, const void *str2)
{
    sentence_t *sent1 = *(sentence_t **)str1;
    sentence_t *sent2 = *(sentence_t **)str2;
    size_t cnt1 = word_count(sent1->str);
    size_t cnt2 = word_count(sent2->str);

    if(cnt1 != cnt2) {
        return (cnt1 > cnt2) ? 1: -1;
    }
    size_t len1 = wcslen(sent1->str);
    size_t len2 = wcslen(sent2->str);
    if(len1 != len2) {
        return (len1 > len2) ? 1: -1;
    }
    if(sent1 -> sent_num != sent2 -> sent_num) {
        if (sent1->sent_num > sent2->sent_num)
            return 1;
        if (sent1->sent_num < sent2->sent_num)
            return -1;
        if (sent1->sent_num == sent2->sent_num)
            return 0;

    }
    return 0;
}

void command9(text_t* text) 
{
    for (int i = 0; i < text->count_sentence; i++) {
        (text->text[i])->sent_num = i + 1;
    }
    qsort(text->text, text->count_sentence, sizeof(sentence_t *), *compare_sent);
}

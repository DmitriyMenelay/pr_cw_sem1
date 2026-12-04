#include "command3.h"
#include "command2.h"
#include <stdlib.h>

int compare(const void *str1, const void *str2)
{
    sentence_t *sent1 = *(sentence_t **)str1;
    sentence_t *sent2 = *(sentence_t **)str2;
    size_t cnt1 = word_count(sent1->str);
    size_t cnt2 = word_count(sent2->str);
    if (cnt1 > cnt2)
        return -1;
    if (cnt1 < cnt2)
        return 1;
    if (cnt1 == cnt2) {
        if (sent1->sent_num > sent2->sent_num)
            return 1;
        if (sent1->sent_num < sent2->sent_num)
            return -1;
        if (sent1->sent_num == sent2->sent_num)
            return 0;
    }
    return 0;
}

void command3(text_t *text)
{
    for (int i = 0; i < text->count_sentence; i++) {
        (text->text[i])->sent_num = i + 1;
    }
    qsort(text->text, text->count_sentence, sizeof(sentence_t *), *compare);
}

#include "command2.h"
#include "check.h"
#include "free_mem.h"
#include <string.h>

size_t word_count(const wchar_t *str)
{
    size_t i = 0;
    size_t count = 0;
    while (str[i] != '\0') {
        while (!is_word(str[i]) && str[i] != '\0')
            i++;
        if (str[i] == '\0')
            continue;
        while (is_word(str[i]))
            i++;
        count++;
    }
    return count;
}

void del_sent(text_t *text)
{
    int cnt = text->count_sentence;
    for (int i = 0; i < cnt; i++) {
        if (word_count((text->text[i])->str) % 3 == 0) {
            free_sent(text->text[i]);
            memmove(&(text->text[i]), &(text->text[i + 1]), sizeof(sentence_t *) * (cnt - i - 1));
            cnt--;
            i--;
        }
    }
    text->count_sentence = cnt;
}

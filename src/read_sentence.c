#include "read_sentence.h"
#include <stdio.h>

sentence_t *read_sentence()
{
    wchar_t ch = ' ';
    size_t size = SIZE_STEP;
    wchar_t *str = (wchar_t *)malloc(size);
    if (str == NULL) {
        wprintf(L"Error: malloc can't find free memory");
        return NULL;
    }

    int previous = 0;
    int current = 0;
    int is_end = 0;
    int index = 0;

    while (ch == ' ' || ch == '\t' || ch == '\n') {
        previous = current;
        ch = getwchar();
        current = (ch == '\n');
        if (current == 1 && previous == 1) {
            sentence_t *s1 = (sentence_t *)malloc(sizeof(sentence_t));
            s1->str = L'\0';
            s1->size = 1;
            s1->is_end = 1;
            free(str);
            return s1;
        }
    }

    while (ch != '.' && ch != '!' && ch != '?') {
        if ((size < sizeof(wchar_t) + 16 + sizeof(wchar_t) * (index + 1))) {
            size += SIZE_STEP * sizeof(wchar_t);
            wchar_t *ptr = realloc(str, size);
            if (!ptr) {
                wprintf(L"Error: realloc can't find free memory\n");
                free(str);
                return NULL;
            }
            str = ptr;
        }
        if (ch == '\n') {
            current = 1;
            ch = ' ';
        }
        str[index] = ch;
        index++;
        ch = getwchar();
        previous = current;
        current = (ch == '\n');
        if (current == 1 && previous == 1) {
            is_end = 1;
            index--;
            ch = '\0';
            break;
        }
    }

    str[index] = ch;
    str[index + 1] = '\0';

    sentence_t *s = (sentence_t *)malloc(sizeof(sentence_t));
    s->str = str;
    s->size = size;
    s->is_end = is_end;
    return s;
}

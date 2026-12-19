#include "command1.h"
#include "check.h"
#include <wctype.h>

int print_upper_word(const wchar_t *str, int cnt, int flag)
{
    size_t i = 0;

    while (str[i] != L'\0') {
        int first = 0;
        int last = 0;
        while (str[i] != '\0' && !is_word(str[i]))
            i++;
        if (str[i] == '\0')
            continue;
        if (iswupper(str[i]))
            first = 1;
        size_t start = i;
        while (is_word(str[i]))
            i++;
        if (iswupper(str[i - 1]))
            last = 1;
        size_t end = i;
        if (first == 1 && last == 1) {
            if (flag == 0)
                wprintf(L"%d.%.*ls", cnt, (int)(end - start), &(str[start]));
            else if (flag == 1)
                wprintf(L" %d.%.*ls", cnt, (int)(end - start), &(str[start]));
            flag = 1;
        }
    }
    return flag;
}

void command1(text_t *text)
{
    int cnt = text->count_sentence;
    int flag = 0; // ==1 if at least one sentence was been printed

    for (int i = 0; i < cnt; i++) {
        sentence_t *sent = text->text[i];
        wchar_t *str = sent->str;
        flag = print_upper_word(str, i + 1, flag);
    }
    wprintf(L"\n");
}

#include "command4.h"
#include <wctype.h>

void read_freq(text_t *text, int *nums)
{
    for (int i = 0; i < 10; i++) {
        nums[i] = 0;
    }
    for (int i = 0; i < text->count_sentence; i++) {
        sentence_t *sent = text->text[i];
        int j = 0;
        while (sent->str[j] != '\0') {
            if (iswdigit(sent->str[j])) {
                int ch = sent->str[j] - L'0';
                nums[ch]++;
            }
            j++;
        }
    }
}

size_t count_digit(int n)
{
    int count = 0;
    do {
        n = n / 10;
        count++;
    } while (n > 0);
    return count;
}

size_t new_len(wchar_t *str, int *nums)
{
    size_t len = 0;
    int j = 0;
    while (str[j] != '\0') {
        if (iswdigit(str[j])) {
            len = len + count_digit(nums[str[j] - L'0']);
        } else
            len++;
        j++;
    }
    len++;
    return len;
}

wchar_t *build_new(wchar_t *old_str, int *nums)
{
    size_t len = new_len(old_str, nums);
    wchar_t *new_str = (wchar_t *)malloc(len * sizeof(wchar_t));
    if (new_str == NULL) {
        return NULL;
    }
    int j;
    int i;
    for (i = 0, j = 0; old_str[i] != L'\0'; i++) {
        if (iswdigit(old_str[i])) {
            int freq = nums[old_str[i] - L'0'];
            size_t cnt = count_digit(freq);
            for (int k = 0; k < (int)cnt; k++) {
                int ch = freq % 10;
                freq = freq / 10;
                new_str[j + cnt - k - 1] = ch + L'0';
            }
            j += cnt;
        } else {
            new_str[j] = old_str[i];
            j++;
        }
    }
    new_str[j] = '\0';
    return new_str;
}

void command4(text_t *text)
{
    int nums[10];
    read_freq(text, nums);
    for (int i = 0; i < text->count_sentence; i++) {
        sentence_t *sent = text->text[i];
        wchar_t *str = sent->str;
        wchar_t *new_str = build_new(str, nums);
        if (new_str == NULL) {
            wprintf(L"Error: can't build new str\n");
            break;
        }
        free(str);
        sent->size = sizeof(str);
        sent->str = new_str;
    }
}

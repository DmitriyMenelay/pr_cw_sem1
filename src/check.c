#include "check.h"

wchar_t WORD_SIGN[] = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                      L"abcdefghijklmnopqrstuvwxyz"
                      L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШ"
                      L"ЩЪЫЬЭЮЯабвгдеёжзийклмнопрс"
                      L"туфхцчшщъыьэюя0123456789@$#№%^*_-";

int is_word(wchar_t ch)
{
    size_t len = wcslen(WORD_SIGN);
    for (size_t i = 0; i < len; i++) {
        if (WORD_SIGN[i] == ch)
            return 1;
    }
    return 0;
}

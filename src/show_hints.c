#include "show_hints.h"
#include <stdio.h>
#include <wchar.h>

void show_hints()
{
    wprintf(L"1. Вывод слов с заглавными краями и их позиции.\n");
    wprintf(L"2. Удаление по числу слов, кратному трём.\n");
    wprintf(L"3. Сортировка по количеству слов.\n");
    wprintf(L"4. Замена цифр их частотой.\n");
    wprintf(L"5. Вывод контекста вхождений набора слов и их позицию в тексте.\n");
    wprintf(L"6. Вывести этот текст.\n");
}

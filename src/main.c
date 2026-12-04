#include "menu.h"
#include <locale.h>
#include <stdio.h>
#include <wchar.h>

int main()
{
    setlocale(LC_CTYPE, "");
    wprintf(L"Course work for option 4.26, created by Dmitriy Makovoz.\n");
    menu();
    return 0;
}

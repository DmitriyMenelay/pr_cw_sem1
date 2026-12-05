#include "command5.h"
#include "check.h"

void command5(sentence_t* sent, text_t* text)
{
    wchar_t** list = word_list(sent);
    int i = 0;
    while(list[i]) {
        wprintf(L"%ls", list[i]);
        i++;

    }
    text_t* txt = text;
    if(txt) ;
}

wchar_t** word_list(sentence_t* sent)
{
    size_t size = sizeof(wchar_t**) * SIZE_STEP;
    wchar_t** list = malloc(size);
    for(size_t i = 0; i < (size / sizeof(wchar_t**)); i++) {
        list[i] = (wchar_t*)malloc((sent->size));
    }
    
    wchar_t* str = sent->str;
    int index = 0;
    int count = 0;
    while(str[index] != L'\0') {
        if((int)size + 5 < count) {
            size += SIZE_STEP * sizeof(wchar_t**);
            wchar_t** ptr = realloc(list, size);
            if(ptr == NULL) {
                wprintf(L"Error: sentence too long");
                for(size_t i; i < size; i++) {
                    free(list[i]);
                    free(list);
                }
                return NULL;
            }
            list = ptr;
        }
        int j = 0;
        while(str[index] != L'\0' && !is_word(str[index])) {
            index++;
        }
        while(str[index] != L'\0' && is_word(str[index])) {
            list[count][j] = str[index];
            j++;
            index++;
        }
        count++; 
        list[count][j] = L'\0';
    }
    count--;

    return list;
}

                  

#include "command5.h"
#include "check.h"
#include "sent_compare.h"
#include <wctype.h>

words_t* word_list(wchar_t* str)
{
    size_t size = sizeof(word_t) * SIZE_STEP;
    word_t* list = malloc(size);
    
    size_t index = 0;
    size_t count = 0;

    while(str[index] != L'\0') {

        // memory allocation if mem is out
        if((size / (sizeof(word_t)) == count)) {
            size += SIZE_STEP * sizeof(word_t);
            word_t* ptr = realloc(list, size);
            if(ptr == NULL) {
                wprintf(L"Error: sentence too long\n");
                free(list);
                return NULL;
            }
            list = ptr;
        }
        
        // pointer to start of word
        while(!is_word(str[index]) && str[index] != L'\0') {
            index++;
        }
        if(str[index] == L'\0') break;
        list[count].start = &(str[index]);
        
        // pointer to end of word
        while(is_word(str[index]) && str[index] != L'\0') {
            index++;
        }
        list[count].end = &(str[index]);
        count++;

        if(wcschr(L".!?", str[index])) break;
        if(str[index] == L'\0') break;
    }

    words_t* w = (words_t*)malloc(sizeof(words_t));
    if(w == NULL) {
        wprintf(L"Error: can't find memory to make words_t\n");
        free(list);
        return NULL;
    }
    w->word = list;
    w->capacity = size;
    w->count = count;
    return w;
}

void command5(sentence_t* sent, text_t* text)
{
    words_t* check_list = word_list(sent->str);
    if(check_list == NULL) {
        wprintf(L"Error: can't find free memory\n");
        return;
    }
    
    if(check_list->count == 0) {
        wprintf(L"Error: empty query\n");
        free(check_list->word);
        free(check_list);
        return;
    }

    remove_duplicates_word(check_list);
     
    for(size_t j = 0; (int)j < text->count_sentence; j++) { //index of sent in text  
        words_t* words_list = word_list((text->text[j])->str);
        if(words_list == NULL) {
            wprintf(L"Error: command5 break\n");
            free((check_list->word));
            free(check_list);
            return;
        }    
        for(size_t k = 0; k < words_list->count; k++) { //word in sentence
            for(size_t i = 0; i < check_list->count; i++) { //words in check list
                if(is_word_equal(&check_list->word[i], &words_list->word[k])) {

                    wprintf(L"Sentence: %zu; word: %zu; target:",
                            j + 1, k + 1);
                    if((int)((check_list->word[i]).end - (check_list->word[i]).start) != 0){
                        putwchar(L' ');
                        for(int l = 0; l < (int)((check_list->word[i]).end - (check_list->word[i]).start); l++) {
                            putwchar(towlower(check_list->word[i].start[l]));
                        }
                    }
                    putwchar(L'\n');

                    wprintf(L"Before:");
                    if(k > 0) 
                    wprintf(L" %.*ls",
                            (int)((words_list->word[k - 1]).end - (words_list->word[0]).start),
                            ((words_list->word[0]).start)); 

                    wprintf(L"\nAfter:");
                    if(k + 1 < words_list->count)
                    wprintf(L" %.*ls",
                            (int)((words_list->word[words_list->count - 1]).end - (words_list->word[k+1]).start),
                            ((words_list->word[k+1]).start));

                    putwchar(L'\n');

                }
            }
        }
    free((words_list->word));
    free(words_list);
    }
    free((check_list->word));
    free(check_list);
}
                  

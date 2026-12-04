#include "command4.h"
#include <wctype.h>

void read_freq(text_t *text, int* nums)
{
    for(int i = 0; i < 10; i++) {
        nums[i] = 0; 
    }
    for(int i = 0; i < text->count_sentence; i++) {
       sentence_t* sent = text->text[i];
       int j = 0;
       while(sent->str[j] != '\0') {
           if(iswdigit(sent->str[j])) {
               int ch = sent->str[j] - L'0';
               nums[ch]++;
           }
           j++;
       }
    }
}

void command4(text_t* text)
{
    int nums[10];
    read_freq(text, nums);
    for(int i = 0; i < text->count_sentence; i++) {
       sentence_t* sent = text->text[i];
       int j = 0;
       while(sent->str[j] != '\0') {
           if(iswdigit(sent->str[j])) {
               int ch = sent->str[j] - L'0';
               sent->str[j] = nums[ch] + L'0';
           }
           j++;
       }
    }
}
           


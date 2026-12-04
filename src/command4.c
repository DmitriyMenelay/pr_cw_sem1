#include "command4.h"
#include <wctype.h>

void read_freq(text_t *text, rate_t* rate)
{
    for(int i = 0; i < 10; i++) {
        rate[i].number = i;
        rate[i].freq = 0;
    }
    for(int i = 0; i < text->count_sentence; i++) {
       sentence_t* sent = text->text[i];
       int j = 0;
       while(sent->str[j] != '\0') {
          if(iswdigit(sent->str[j])) rate[sent->str[j] - L'0'].freq++;
          j++;
       }
    }
}

void command4(text_t* text)
{
    rate_t nums[10];
    read_freq(text, nums);
    for(int i = 0; i < text->count_sentence; i++) {
       sentence_t* sent = text->text[i];
       int j = 0;
       while(sent->str[j] != '\0') {
          if(iswdigit(sent->str[j])) sent->str[j] = nums[nums[sent->str[j] + L'0']].freq;
          j++;
       }
    }
}
           


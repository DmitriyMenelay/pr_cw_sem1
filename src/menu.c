#include "menu.h"
#include "read_sentence.h"
#include "show_hints.h"
#include <stdio.h>
#include "read_text.h"
#include "free_mem.h"
#include "command1.h"

int menu() {
  int state;
  if (wscanf(L"%d", &state) != 1) {
    wprintf(L"Error: Incorrect value\n");
    return 0;
  }
  if(state != 6) getwchar();

  switch (state) {
  case 0:
    text_t* text = read_text();
    if(text == NULL) {
        wprintf(L"Error: text is NULL");
        return 0;
    }
    for(int i = 0; i < text->count_sentence; i++) {
        sentence_t* out = text->text[i];
        wprintf(L"%ls\n", out->str);
    }
    free_text(text);
    break;
  case 1:
    text_t *text1 = read_text();
    if(text1 == NULL) {
        wprintf(L"Error: text is NULL");
        return 0;
    }
    command1(text1);
    free_text(text1);
    break;
  // case 1:
  // case 1:
  // case 1:
  case 6:
    show_hints();
    break;
  default:
    wprintf(L"Error: Type a number from 0 to 6!\n");
  }
  return 0;
}

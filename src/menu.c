#include "menu.h"
#include "command1.h"
#include "command2.h"
#include "command3.h"
#include "command4.h"
#include "command5.h"
<<<<<<< HEAD
#include "command9.h"
=======
>>>>>>> a71df70ca667e8a02f8383de6dc7ab9d6e546625
#include "free_mem.h"
#include "read_sentence.h"
#include "read_text.h"
#include "show_hints.h"
#include <stdio.h>

static int null_check(text_t *text)
{
    if (text == NULL) {
        wprintf(L"Error: text is NULL");
        return 0;
    }
    return 1;
}

static sentence_t *read_check()
{
    size_t size = sizeof(wchar_t) * SIZE_STEP;
    wchar_t *word = malloc(size);
    size_t i = 0;
    wchar_t ch = getwchar();
    while (ch != L'\n') {
        if ((size < 16 + sizeof(wchar_t) * (i + 2))) {
            size += SIZE_STEP * sizeof(wchar_t);
            wchar_t *ptr = realloc(word, size);
            if (!ptr) {
                wprintf(L"Error: realloc can't find free memory\n");
                free(word);
            }
            word = ptr;
        }

        word[i] = ch;
        i++;
        ch = getwchar();
    }
    word[i] = L'\0';
    sentence_t *sent = malloc(sizeof(sentence_t));
    sent->str = word;
    return sent;
}

static void print_sentence(text_t *text)
{
    for (int i = 0; i < text->count_sentence; i++) {
        sentence_t *out = text->text[i];
        wprintf(L"%ls\n", out->str);
    }
}

static void run_process(int state)
{
    switch (state) {
        case 0: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            print_sentence(text);
            free_text(text);
            break;
        }

        case 1: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            command1(text);
            free_text(text);
            break;
        }

        case 2: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            del_sent(text);
            print_sentence(text);
            free_text(text);
            break;
        }

        case 3: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            command3(text);
            print_sentence(text);
            free_text(text);
            break;
        }

        case 4: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            command4(text);
            print_sentence(text);
            free_text(text);
            break;
        }

        case 5: {
            sentence_t *sent = read_check();
            text_t *text = read_text();
            if (!null_check(text))
                break;
            command5(sent, text);
            free_text(text);
            free_sent(sent);
            break;
        }

<<<<<<< HEAD
        case 6: {
            show_hints();
            break;
        }

        case 9: {
            text_t *text = read_text();
            if (!null_check(text))
                break;
            command9(text);
            print_sentence(text);
            free_text(text);
            break;
        }

=======
        case 6:
            show_hints();
            break;
>>>>>>> a71df70ca667e8a02f8383de6dc7ab9d6e546625
        default:
            wprintf(L"Error: Type a number from 0 to 6!\n");
    }
}

int menu()
{
    int state;
    if (wscanf(L"%d", &state) != 1) {
        wprintf(L"Error: Incorrect value\n");
        return 0;
    }
    if (state != 6)
        getwchar();
    run_process(state);
    return 0;
}

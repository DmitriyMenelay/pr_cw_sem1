#include "read_text.h"
#include "free_mem.h"
#include "sent_compare.h"

text_t *read_text()
{
    sentence_t *sent;
    size_t size = SENT_STEP * sizeof(sentence_t *);
    sentence_t **text = (sentence_t **)malloc(size);
    int sent_cnt = 0;

    if (text == NULL) {
        wprintf(L"Error: malloc can't find free memory");
        return NULL;
    }

    sent = read_sentence();
    if (sent == NULL) {
        free(text);
        return NULL;
    }
    while (sent->is_end != 1) {
        if (size < (sent_cnt + 1) * sizeof(sentence_t *)) {
            size += SENT_STEP * sizeof(sentence_t *);
            sentence_t **ptr = realloc(text, size);
            if (!ptr) {
                free_sent(sent);
                wprintf(L"Error: realloc can't find free memory\n");
                free_data(text, sent_cnt);
                return NULL;
            }
            text = ptr;
        }
        if (*(sent->str) == '.' || *sent->str == '?' || *sent->str == '!') {
            free_sent(sent);
            sent = read_sentence();
            continue;
        }
        text[sent_cnt] = sent;
        sent_cnt++;
        sent = read_sentence();
        if (sent == NULL) {
            free_data(text, sent_cnt);
            return NULL;
        }
    }
    free_sent(sent);
    text_t *t = malloc(sizeof(text_t));
    if (t == NULL) {
        wprintf(L"Error: text can't be save");
        free_data(text, sent_cnt);
        return NULL;
    }
    t->text = text;
    t->count_sentence = sent_cnt;
    t->size = size;
    t = remove_duplicates(t);
    return t;
}

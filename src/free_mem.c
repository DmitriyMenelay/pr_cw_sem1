#include "free_mem.h"

void free_sent(sentence_t *sent)
{
    if (sent != NULL) {
        free(sent->str);
        free(sent);
    }
}

void free_text(text_t *text)
{
    if (text != NULL) {
        for (int i = 0; i < text->count_sentence; i++) {
            free_sent(text->text[i]);
        }
        free(text->text);
        free(text);
    }
}

void free_data(sentence_t **data, int sent_cnt)
{
    for (int i = 0; i < sent_cnt; i++) {
        free_sent(data[i]);
    }
    free(data);
}

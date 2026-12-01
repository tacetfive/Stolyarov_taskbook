#include <stdio.h> /* getchar */
#include <stdlib.h> /* malloc, free */
#include <string.h> /* memcpy */

enum { INITIAL_VEC_CAPACITY = 2 };
enum char_type {
        LINE_FEED = 0,
        SEPARATOR = 1,
        QUOTE = 2,
        REGULAR = 3,
        ESCAPE = 4,
        };

struct cmd_arg {
    char *wrd;
    int size;
    int capacity;
    struct cmd_arg *next;
};

void print_cmd( struct cmd_arg **cmd_head )
{
    struct cmd_arg *tmp = *cmd_head;
    while(tmp) {
        printf("[%s]\n", tmp->wrd);
        tmp = tmp->next;
    }
}

int clean_list( struct cmd_arg **cmd_head, struct cmd_arg **cmd_tail)
{
    while(*cmd_head) {
        *cmd_tail = (*cmd_head)->next;
        free((*cmd_head)->wrd);
        free(*cmd_head);
        *cmd_head = *cmd_tail;
    }
    return 0;
}

int char_analysis(char c, int is_quote, int is_escape )
{
    enum char_type char_type;
    if ( (c == '\t' || c == ' ' || c == '\v') && !is_quote && !is_escape )
        char_type = SEPARATOR;
    else if ( c == '\n' || c == '\r' || c == '\0' )
        char_type = LINE_FEED;
    else if ( c == '"' && !is_escape )
        char_type = QUOTE;
    else if ( c == '\\' && !is_escape )
        char_type = ESCAPE;
    else
        char_type = REGULAR;
    return char_type;
}

int resize_vc(struct cmd_arg **cur_arg)
{
    char *inc_wrd = malloc((*cur_arg)->capacity << 1);
    memcpy(inc_wrd, (*cur_arg)->wrd, (*cur_arg)->capacity);
    free((*cur_arg)->wrd);
    (*cur_arg)->wrd = inc_wrd;
    (*cur_arg)->capacity <<= 1;
    return 0;
}

int put_c(char c, struct cmd_arg **cur_arg)
{
    if (*cur_arg == NULL) {
        *cur_arg = malloc(sizeof(struct cmd_arg));
        (*cur_arg)->wrd = malloc(INITIAL_VEC_CAPACITY);
        (*cur_arg)->capacity = INITIAL_VEC_CAPACITY;
        (*cur_arg)->size = 0;
        (*cur_arg)->next = NULL;
    }
    (*cur_arg)->wrd[(*cur_arg)->size] = c;
    ++((*cur_arg)->size);
    if ( (*cur_arg)->size >= (*cur_arg)->capacity )
        resize_vc(cur_arg);
    return 0;
}

int add_to_tail(struct cmd_arg *new_arg, struct cmd_arg **cmd_head, 
                struct cmd_arg **cmd_tail)
{
    if ( *cmd_head == NULL ) {
        *cmd_head = new_arg;
        *cmd_tail = *cmd_head;
    } else {
        (*cmd_tail)->next = new_arg;
        *cmd_tail = new_arg;
    }
    return 0;
}



int main(int argc, char **argv)
{
    enum char_type char_type;
    int is_quote = 0;
    int is_escape = 0;
    char c;
    char s_term = '\0';
    struct cmd_arg *cmd_head = NULL;
    struct cmd_arg *cmd_tail = NULL;
    struct cmd_arg *new_arg = NULL;
    printf("> ");
    while ( (c = getchar()) != EOF ) {
        char_type = char_analysis(c, is_quote, is_escape);
        switch (char_type) {
        case LINE_FEED:
            if (new_arg) {
                put_c(s_term, &new_arg);
                add_to_tail(new_arg, &cmd_head, &cmd_tail);
                new_arg = NULL;
            }
            if (is_quote) {
                printf("Command error: unmatched quotes\n");
                is_quote = 0;
            } else if (cmd_head)
                print_cmd(&cmd_head);
            clean_list(&cmd_head, &cmd_tail);
            is_escape = 0;
            printf("> ");
            break;
        case SEPARATOR:
            if (new_arg) {
                put_c(s_term, &new_arg);
                add_to_tail(new_arg, &cmd_head, &cmd_tail);
                new_arg = NULL;
            }
            break;
        case QUOTE:
            if ( is_quote && !new_arg && !is_escape ) {
                put_c(s_term, &new_arg);
                add_to_tail(new_arg, &cmd_head, &cmd_tail);
                new_arg = NULL;
            }
            is_quote = !is_quote;
            break;
        case ESCAPE:
            is_escape = 1;
            break;
        case REGULAR:
            put_c(c, &new_arg);
            if ( is_escape )
                is_escape = 0;
            break;
        }
    }
    return 0;
}

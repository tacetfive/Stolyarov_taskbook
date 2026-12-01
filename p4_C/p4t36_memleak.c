#include <stdio.h> /* getchar */
#include <stdlib.h> /* malloc, free */
#include <string.h> /* memcpy */

enum { INITIAL_VEC_CAPACITY = 2 };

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
        free(*cmd_head);
        *cmd_head = *cmd_tail;
    }
    return 0;
}

int is_separator(char c)
{
    return ( c == '\t' || c == ' ' || c == '\v' );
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
    int is_quote = 0;
    char c;
    char s_term = '\0';
    struct cmd_arg *cmd_head = NULL;
    struct cmd_arg *cmd_tail = NULL;
    struct cmd_arg *new_arg = NULL;
    printf("> ");
    while ( (c = getchar()) != EOF ) {
        if ( c == '\n' || c == '\r' || c == '\0' ) {
            if (cmd_head) {
                put_c(s_term, &new_arg);
                add_to_tail(new_arg, &cmd_head, &cmd_tail);
                new_arg = NULL;
                if (is_quote)
                    printf("Command error: unmatched quotes\n");
                else
                    print_cmd(&cmd_head);
                clean_list(&cmd_head, &cmd_tail);
            }
            printf("> ");
        } else if ( is_separator(c) && !is_quote ) {
            while ( is_separator(c = getchar()) ) {}
            put_c(s_term, &new_arg);
            add_to_tail(new_arg, &cmd_head, &cmd_tail);
            new_arg = NULL;
            put_c(c, &new_arg);
        } else if ( c == '"' ) {
            is_quote = !is_quote;
        } else {
            put_c(c, &new_arg);
        }
    }
    return 0;
}

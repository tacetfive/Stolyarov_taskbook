#include <unistd.h> /* execvp() */
#include <stdio.h> /* stderr */
#include <stdlib.h> /* exit() */
#include <sys/wait.h> /* waitpid */
#include <string.h> /* strcmp */
#include <errno.h>

#ifndef SEPARATOR
#define SEPARATOR ";;"
#endif

struct process {
    int idx;
    pid_t p;
    struct process *next;
};

void add_to_tail(struct process **head, struct process *new_node)
{
    struct process *tmp;
    tmp = *head;
    new_node->next = NULL;
    if (tmp == NULL) {
        *head = new_node;
    } else {
        while(tmp->next != NULL)
            tmp = tmp->next;
        tmp->next = new_node;
    }
}

void clear_list(struct process *head)
{
    struct process *tmp;
    while(head) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}

void analyze_argv(int argc, char **argv, struct process **prc_list)
{
    int idx;
    int argv_idx = 1;
    struct process *temp;
    for (idx = 0; idx < argc; ++idx) {
        if (argv[argv_idx] == NULL) 
            return;
        while((argv[argv_idx] && !strcmp(argv[argv_idx], SEPARATOR))) {
            argv[argv_idx] = NULL; /* no leak bc argv is static alloc */
            argv_idx++;
        }
        if (argv[argv_idx]) {
            temp = malloc(sizeof(struct process));
            temp->idx = argv_idx;
            add_to_tail(prc_list, temp);
        }
        /* end of command line */
        while((argv[argv_idx] && strcmp(argv[argv_idx], SEPARATOR)))
            argv_idx++;
    }
}

int main(int argc, char **argv)
{
    struct process *prc_list = NULL;
    struct process *prc_curr;
    int w_status;
    pid_t w; /* for wait function */

    analyze_argv(argc, argv, &prc_list);
    prc_curr = prc_list;

    while(prc_curr) {
        prc_curr->p = fork();
        if (prc_curr->p == 0) {
            execvp(argv[prc_curr->idx], argv + prc_curr->idx );
            perror(argv[prc_curr->idx]);
            fflush(stderr);
            _exit(1);
        }
        prc_curr = prc_curr->next;
    }
    while(1) {
        prc_curr = prc_list;
        w = waitpid(-1, &w_status, WUNTRACED | WCONTINUED);
        if ( w == -1 && errno == EINTR ) { /* if wait interrupted before end */
            perror("waitpid");
            continue;
        } else if ( w == -1 && errno == ECHILD ) { /* no child processes */
            break;
        } else if ( w > 0 ) {
            while(prc_curr) {
                if (w == prc_curr->p) {
                    if (WIFEXITED(w_status)) {
                        printf("Program %s exited with code %d\n", 
                                    argv[prc_curr->idx], WEXITSTATUS(w_status));
                    } else {
                        printf("Program %s killed by signal %d\n", 
                                    argv[prc_curr->idx], WTERMSIG(w_status));
                    }
                }
                prc_curr = prc_curr->next;
            }
        }
    }
    exit(EXIT_SUCCESS);
}





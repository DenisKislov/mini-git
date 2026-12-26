#ifndef BRANCH_H
#define BRANCH_H
#include "core.h"

typedef struct branch_t {
    char name[50];
    commit_t* head_commit; 
} branch_t;

extern branch_t branch_table[100];
extern int branch_count;
extern commit_t* current_head;
extern char active_branch[50];

void branch_update_active(commit_t *new_head);
void branch_create(commit_t *commit_t, char *branch_name);
commit_t *branch_get_head(char *name);
commit_t *branch_checkout(commit_t *commit, char* branch_name);
commit_t *branch_merge(commit_t *commit_1, commit_t *commit_2);

#endif
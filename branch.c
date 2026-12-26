#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "branch.h"
#include "core.h"

branch_t branch_table[100];
int branch_count = 0;
commit_t *current_head = NULL;
char active_branch[50] = "master";

void branch_update_active(commit_t *new_head)
{
    if (active_branch[0] == '\0')
    {
        return;
    }

    for (int i = 0; i < branch_count; i++)
    {
        if (strcmp(branch_table[i].name, active_branch) == 0)
        {
            branch_table[i].head_commit = new_head;
            return;
        }
    }
}

void branch_create(commit_t *commit, char *branch_name)
{
    for (int i = 0; i < branch_count; i++)
    {
        if (strcmp(branch_table[i].name, branch_name) == 0)
        {
            printf("Такая ветка уже существует!\n");
            return;
        }
    }

    strcpy(branch_table[branch_count].name, branch_name);

    branch_table[branch_count].head_commit = commit;

    branch_count = branch_count + 1;
    printf("Ветка %s успешно создана !\n", branch_name);
}

commit_t *branch_get_head(char *name)
{
    for (int i = 0; i < branch_count; i++)
    {
        if (strcmp(name, branch_table[i].name) == 0)
        {
            return branch_table[i].head_commit;
        }
    }
    printf("Ветка с именем %s не найдена\n", name);
    return NULL;
}

commit_t *branch_checkout(commit_t *commit, char* branch_name)
{
    if (commit == NULL)
    {
        printf("Такого коммита не существует");
        return NULL;
    }
    strcpy(active_branch, branch_name);

    current_head = commit;
    printf("выбран коммит %s\n", commit->hash);
    return current_head;
}

commit_t *branch_merge(commit_t *commit_1, commit_t *commit_2)
{
    file_node_t *head = NULL;
    file_node_t *tail = NULL;

    file_node_t *temp_1 = commit_1->files;
    file_node_t *temp_2 = commit_2->files;

    while (temp_1 != NULL)
    {
        if (commit_check_file_exists(commit_2, temp_1->name) == 0)
        {
            file_node_t *clone = (file_node_t *)(malloc(sizeof(file_node_t)));
            clone->address = temp_1->address;
            clone->name = temp_1->name;
            clone->next = NULL;
            strcpy(clone->hash, temp_1->hash);

            if (tail == NULL)
            {
                tail = clone;
                head = clone;
            }
            else
            {
                tail->next = clone;
                tail = clone;
            }
        }
        temp_1 = temp_1->next;
    }

    while (temp_2 != NULL)
    {
        file_node_t *clone = (file_node_t *)(malloc(sizeof(file_node_t)));
        if (clone == NULL)
        {
            printf("Ошибка выделения памяти !");
            return NULL;
        }

        clone->address = temp_2->address;
        clone->name = temp_2->name;
        clone->next = NULL;
        strcpy(clone->hash, temp_2->hash);

        if (tail == NULL)
        {
            tail = clone;
            head = clone;
        }

        else
        {
            tail->next = clone;
            tail = clone;
        }
        temp_2 = temp_2->next;
    }

    commit_t *new_commit = (commit_t *)(malloc(sizeof(commit_t)));
    new_commit->files = head;
    char *buf = (char *)(malloc(sizeof(char) * 512));
    snprintf(buf, 512, "Слияние коммита %s и %s\n", commit_1->message, commit_2->message);
    new_commit->message = buf;
    new_commit->parent = commit_1;

    return commit_make(new_commit, new_commit->message);
}
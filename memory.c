#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"
#include "core.h"

void commit_count_objects(commit_t *commit, int *cnt_com, int *cnt_fil)
{
    char *commit_journal[100];
    char *file_journal[1000];

    int cnt_commit = 0;
    int cnt_files = 0;

    commit_t *temp = commit;

    while (temp != NULL)
    {
        int found = 0;
        for (int i = 0; i < cnt_commit; i++)
        {
            if (strcmp(commit_journal[i], temp->hash) == 0)
            {
                found = 1;

                break;
            }
        }

        if (found == 0)
        {
            commit_journal[cnt_commit] = temp->hash;
            cnt_commit = cnt_commit + 1;

            file_node_t *file_temp = temp->files;
            while (file_temp != NULL)
            {
                int found_file = 0;
                for (int i = 0; i < cnt_files; i++)
                {
                    if (strcmp(file_temp->hash, file_journal[i]) == 0)
                    {
                        found_file = 1;
                        break;
                    }
                }

                if (found_file == 0)
                {
                    file_journal[cnt_files] = file_temp->hash;
                    cnt_files = cnt_files + 1;
                }

                file_temp = file_temp->next;
            }
        }
        temp = temp->parent;
    }

    *cnt_com = cnt_commit;
    *cnt_fil = cnt_files;
    return;
}

void commit_show_memory_saving(commit_t *commit)
{
    int cnt_real_files = 0;
    int cnt_real_commit = 0;
    commit_count_objects(commit, &cnt_real_commit, &cnt_real_files);

    int cnt_all_files = 0;
    int cnt_all_commit = 0;

    commit_t *temp = commit;
    while (temp != NULL)
    {
        file_node_t *file_temp = temp->files;
        while (file_temp != NULL)
        {
            cnt_all_files = cnt_all_files + 1;
            file_temp = file_temp->next;
        }

        cnt_all_commit = cnt_all_commit + 1;
        temp = temp->parent;
    }

    long answer_commit = (cnt_all_commit - cnt_real_commit) * sizeof(commit_t);
    long answer_files = (cnt_all_files - cnt_real_files) * sizeof(file_node_t);

    printf("--------------------Экономия памяти--------------------\n");
    printf("Всего коммитов: %d | уникальных: %d\n", cnt_all_commit, cnt_real_commit);
    printf("Всего файлов: %d | уникальных: %d\n", cnt_all_files, cnt_real_files);
    printf("Сэкономлено ОЗУ: %ld байт\n", answer_commit + answer_files);
    return;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "sha1.h"
#include "core.h"
//#include <direct.h>

commit_t *commit_init_repo(void)
{
    mkdir(".minigit", 0777);
    //mkdir(".minigit");
    commit_t *initial_commit = (commit_t *)malloc(sizeof(commit_t));

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(initial_commit->date, 50, "%Y-%m-%d %H:%M:%S", tm_info);

    if (initial_commit == NULL)
    {
        printf("Ошибка выделения памяти");
        return NULL;
    }

    initial_commit->message = "Initial commit_t";
    initial_commit->files = NULL;
    initial_commit->parent = NULL;
    SHA1(initial_commit->message, initial_commit->hash);

    return initial_commit;
}

commit_t *commit_add_file(commit_t *Current_commit, char *File_way, char *content)
{
    commit_t *New_commit = (commit_t *)malloc(sizeof(commit_t));
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(New_commit->date, 50, "%Y-%m-%d %H:%M:%S", tm_info);

    if (New_commit == NULL)
    {
        printf("Ошибка выделения памяти");
        return NULL;
    }

    New_commit->parent = Current_commit;

    file_node_t *New_FileNode = (file_node_t *)malloc(sizeof(file_node_t));
    if (New_FileNode == NULL)
    {
        printf("Ошибка выделения памяти");
        return NULL;
    }

    SHA1(content, New_FileNode->hash);
    New_FileNode->address = strdup(File_way);
    New_FileNode->name = strdup(File_way);
    New_FileNode->next = Current_commit->files;
    New_commit->files = New_FileNode;
    New_commit->message = strdup("stading...");
    char buf[256];
    snprintf(buf, 256, ".minigit/%s", New_FileNode->hash);

    FILE *file = fopen(buf, "w");
    if (file == NULL)
    {
        printf("Ошибка открытия файла");
        return NULL;
    }

    fputs(content, file);
    fclose(file);

    return New_commit;
}

commit_t *commit_make(commit_t *staging_commit, char *message)
{

    staging_commit->message = strdup(message);

    char buf[2048] = {0};
    int offset = 0;

    offset += snprintf(buf + offset, 2048 - offset, "%s", staging_commit->message);

    if (staging_commit->parent != NULL)
    {
        offset += snprintf(buf + offset, 2048 - offset, "%s", staging_commit->parent->hash);
    }

    offset += snprintf(buf + offset, 2048 - offset, "%s", staging_commit->date);

    file_node_t *current_file = staging_commit->files;
    while (current_file != NULL)
    {
        offset += snprintf(buf + offset, 2048 - offset, "%s", current_file->hash);
        current_file = current_file->next;
    }

    SHA1(buf, staging_commit->hash);

    return staging_commit;
}

void commit_print_history(commit_t *current_commit)
{
    printf("--------------------ИСТОРИЯ КОММИТОВ--------------------\n");

    commit_t *temp = current_commit;

    while (temp != NULL)
    {
        printf("commit_t: %s\n", temp->hash);
        printf("MESSAGE: %s\n", temp->message);
        printf("--------------------------------------------------------\n");

        temp = temp->parent;
    }
}

commit_t *commit_find_hash(commit_t *current_commit, char *hash_com)
{
    commit_t *temp = current_commit;
    while (temp != NULL)
    {
        if (strcmp(temp->hash, hash_com) == 0)
        {
            return temp;
        }

        else
        {
            temp = temp->parent;
        }
    }
    return NULL;
}

void commit_print_files(commit_t *current_commit, char *hash_com)
{
    printf("--------------------ФАЙЛЫ КОММИТА-----------------------\n");
    commit_t *temp = commit_find_hash(current_commit, hash_com);
    if (temp == NULL)
    {
        printf("Ошибка: Коммит с хэшем %s не найден.\n", hash_com);
        return;
    }

    file_node_t *i = temp->files;
    int cnt = 1;
    while (i != NULL)
    {
        printf("%d. %-15s [ХЭШ: %.8s...]\n", cnt, i->name, i->hash);
        cnt = cnt + 1;
        i = i->next;
    }
    printf("--------------------------------------------------------\n");
}

char *commit_get_file_content(commit_t *files_commit, char *files_name)

{
    file_node_t *i = files_commit->files;

    while (i != NULL)
    {
        if (strcmp(files_name, i->name) == 0)
        {
            char buf[256];
            snprintf(buf, 256, "%s%s", ".minigit/", i->hash);

            FILE *file = fopen(buf, "r");
            if (file == NULL)
            {
                printf("Не удалось открыть файл!");
                return NULL;
            }
            long size = fseek(file, 0, SEEK_END) == 0 ? ftell(file) : -1;
            if (size < 0)
            {
                fclose(file);
                return NULL;
            }
            rewind(file);

            char *content = (char *)malloc((size_t)size + 1);

            if (content == NULL)
            {
                printf("Ошибка выделения памяти !");
                fclose(file);
                return NULL;
            }

            size_t read = fread(content, 1, (size_t)size, file);
            content[read] = '\0';

            fclose(file);
            return content;
        }

        i = i->next;
    }
    printf("Ошибка: Файл %s не найден в этом коммите.\n", files_name);
    return NULL;
}

commit_t *commit_remove_file(commit_t *commit, char *path)
{
    commit_t *new_commit = (commit_t *)malloc(sizeof(commit_t));

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(new_commit->date, 50, "%Y-%m-%d %H:%M:%S", tm_info);

    new_commit->files = commit->files;
    new_commit->parent = commit;
    new_commit->message = "remove";

    file_node_t *temp = new_commit->files;
    file_node_t *new_head = NULL;
    file_node_t *tail = NULL;
    while (temp != NULL)
    {
        if ((strcmp(temp->name, path) != 0))
        {
            file_node_t *clone_file = (file_node_t *)malloc(sizeof(file_node_t));
            if (clone_file == NULL)
            {
                printf("Ошибка выделения памяти !");
                return NULL;
            }

            clone_file->address = temp->address;
            strcpy(clone_file->hash, temp->hash);
            clone_file->name = temp->name;

            if (new_head == NULL)
            {
                new_head = clone_file;
                tail = clone_file;
            }

            else
            {
                tail->next = clone_file;
                tail = clone_file;
            }

            temp = temp->next;
        }

        else
        {
            if (tail == NULL)
            {
                new_head = temp->next;
            }
            else
            {
                tail->next = temp->next;
            }
            break;
        }

        temp = temp->next;
    }

    new_commit->files = new_head;
    return new_commit;
}

int commit_check_file_exists(commit_t *commit_t, char *path)
{
    if (commit_t->files == NULL)
    {
        return 0;
    }

    file_node_t *temp = commit_t->files;
    while (temp != 0)
    {
        if (strcmp(temp->name, path) == 0)
        {
            return 1;
        }

        temp = temp->next;
    }
    return 0;
}

void commit_print_info(commit_t *commit)
{
    if (commit == NULL)
    {
        printf("Ошибка: коммит не существует.\n");
        return;
    }

    if (commit->parent != NULL)
    {
        printf("Родитель: %s\n", commit->parent->hash);
    }
    else
    {
        printf("Родитель: (Корень истории)\n");
    }

    printf("Хэш коммита: %s\n", commit->hash);

    printf("Сообщение: %s\n", commit->message);

    printf("Время: %s\n", commit->date);

    commit_print_files(commit, commit->hash);
}

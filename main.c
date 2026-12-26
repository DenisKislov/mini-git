#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core.h"
#include "branch.h"
#include "memory.h"
#ifdef _WIN32
    #include <windows.h>
#endif

int main()
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8); 
        SetConsoleCP(CP_UTF8);       
    #endif

    current_head = commit_init_repo();
    if (current_head == NULL)
    {
        return 1;
    }
    branch_create(current_head, "master");

    int choice;
    int symbol;
    char buffer1[256];
    char buffer2[1024];
    char message[256];

    while (1)
    {
        printf("\n========================================================\n");
        printf("                 MINI-GIT                                 \n");
        printf(" Текущий коммит: %s\n", current_head->hash);
        printf("========================================================\n");
        printf(" РЕДАКТИРОВАНИЕ\n");
        printf(" 1. Добавить файл\n");
        printf(" 2. Удалить файл\n");
        printf(" --- ВЕТВЛЕНИЯ---\n");
        printf(" 3. Создать ветку\n");
        printf(" 4. Переключиться на ветку\n");
        printf(" 5. Слияние веток\n");
        printf(" --- ИНФОРМАЦИЯ---\n");
        printf(" 6. История коммитов\n");
        printf(" 7. Файлы текущего коммита\n");
        printf(" 8. Прочитать содержимое файла\n");
        printf(" 9. Экономии памяти\n");
        printf(" 10.Информация о коммите\n");
        printf(" 11.Перейти к коммиту по хэшу\n");
        printf(" 0. Выход\n");
        printf("========================================================\n");
        printf("Выбери команду: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin) || ferror(stdin))
                break;
            printf("Ошибка ввода! Введи цифру.\n");
            while ((symbol = getchar()) != '\n' && symbol != EOF)
                ;
            continue;
        }

        if (choice == 0)
        {
            printf("\nВыход\n");
            break;
        }
        else if (choice == 1)
        {

            printf("Введите имя и тип файла: ");
            if (scanf("%255s", buffer1) != 1)
                break;
            printf("Введите содержимое файла (в конце END): ");

            while ((symbol = getchar()) != '\n' && symbol != EOF)
                ;

            buffer2[0] = '\0';
            char line[256];

            while (1)
            {
                if (fgets(line, sizeof(line), stdin) == NULL)
                {
                    break;
                }

                if (strcmp(line, "END\n") == 0)
                {
                    break;
                }

                if (strlen(buffer2) + strlen(line) < 1024)
                {
                    strcat(buffer2, line);
                }
                else
                {
                    printf("Лимит символов превышен!\n");
                    break;
                }
            }

            if (feof(stdin) || ferror(stdin))
                break;
            printf("Введите сообщение для коммита: ");
            if (scanf(" %255[^\n]", message) != 1)
                break;
            commit_t *temp_commit = commit_add_file(current_head, buffer1, buffer2);
            if (temp_commit != NULL)
            {
                current_head = commit_make(temp_commit, message);
                branch_update_active(current_head);
                printf("Файл добавлен, коммит создан\n");
            }
        }
        else if (choice == 2)
        {
            printf("Введите имя файла для удаления: ");
            if (scanf("%255s", buffer1) != 1)
                break;

            if (commit_check_file_exists(current_head, buffer1) == 0)
            {
                printf("Такого файла нет в текущем коммите!\n");
                continue;
            }

            printf("Введите сообщение для коммита: ");
            if (scanf(" %255[^\n]", message) != 1)
                break;
            commit_t *temp_commit = commit_remove_file(current_head, buffer1);
            if (temp_commit != NULL)
            {
                current_head = commit_make(temp_commit, message);
                branch_update_active(current_head);
                printf("Файл удален из истории, новый коммит создан!\n");
            }
        }
        else if (choice == 3)
        {
            printf("Введите имя новой ветки: ");
            if (scanf(" %255[^\n]", buffer1) != 1)
                break;
            branch_create(current_head, buffer1);
        }
        else if (choice == 4)
        {
            printf("Введите имя ветки для переключения: ");
            if (scanf(" %255[^\n]", buffer1) != 1)
                break;
            commit_t *target = branch_get_head(buffer1);
            if (target != NULL)
            {
                current_head = branch_checkout(target, buffer1);
            }
        }
        else if (choice == 5)
        {
            printf("Введите имя ветки, с которой хотите слить текующую: ");
            if (scanf(" %255[^\n]", buffer1) != 1)
                break;
            commit_t *target = branch_get_head(buffer1);
            if (target != NULL)
            {
                current_head = branch_merge(current_head, target);
                branch_update_active(current_head);
                printf("Слияние завершено!\n");
            }
        }
        else if (choice == 6)
        {
            commit_print_history(current_head);
        }
        else if (choice == 7)
        {
            commit_print_files(current_head, current_head->hash);
        }
        else if (choice == 8)
        {
            printf("Введите имя файла: ");
            if (scanf("%255s", buffer1) != 1)
                break;
            char *content = commit_get_file_content(current_head, buffer1);
            if (content != NULL)
            {
                printf("\n--- СОДЕРЖИМОЕ ФАЙЛА ---\n%s\n------------------------\n", content);
                free(content);
            }
        }
        else if (choice == 9)
        {
            commit_show_memory_saving(current_head);
        }

        else if (choice == 10)
        {
            printf("Введите хэш коммита (или напишите HEAD, чтобы посмотреть текущий): ");
            if (scanf("%255s", buffer1) != 1)
                break;

            if (strcmp(buffer1, "HEAD") == 0)
            {
                commit_print_info(current_head);
            }
            else
            {
                commit_t *target = commit_find_hash(current_head, buffer1);
                if (target != NULL)
                {
                    commit_print_info(target);
                }
                else
                {
                    printf("Ошибка: Коммит с хэшем %s не найден в текущей истории!\n", buffer1);
                }
            }
        }

        else if (choice == 11)
        {
            printf("Введите хэш коммит, к которому желаете перейти ");
            if (scanf("%255s", buffer1) != 1)
                break;

            commit_t *target = commit_find_hash(current_head, buffer1);

            if (target != NULL)
            {
                current_head = target;
                active_branch[0] ='\0';
                printf("----------------------------------------\n");
                printf("Вы находитесь на коммите: %s\n", target->hash);
                printf("----------------------------------------\n");
            }
            else
            {
                printf("Ошибка: Коммит с хэшем '%s' не найден в текущей истории!\n", buffer1);
            }
        }

        else
        {
            printf("Неизвестная команда.\n");
        }
    }

    return 0;
}
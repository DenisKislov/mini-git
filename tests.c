#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "core.h"

// 1. Тест инициализации репозитория
void test_init_repo() {
    printf("[1/5] Тест инициализации репозитория (commit_init_repo)... ");
    
    commit_t *root = commit_init_repo();
    
    assert(root != NULL);
    assert(root->parent == NULL);
    assert(root->files == NULL);
    assert(strcmp(root->message, "Initial commit_t") == 0);
    // Проверяем, что хэш сгенерировался (не пустая строка)
    assert(strlen(root->hash) > 0); 
    
    printf("PASSED\n");
}

// 2. Тест добавления и фиксации файла
void test_add_and_make_commit() {
    printf("[2/5] Тест добавления файла (commit_add_file & commit_make)... ");
    
    commit_t *root = commit_init_repo();
    char *filename = "test_file.txt";
    char *content = "Hello, Mini-GIT!";
    
    // Добавляем файл в staging
    commit_t *staging = commit_add_file(root, filename, content);
    assert(staging != NULL);
    assert(staging->parent == root);
    assert(staging->files != NULL);
    assert(strcmp(staging->files->name, filename) == 0);
    assert(strcmp(staging->message, "stading...") == 0);
    
    // Фиксируем коммит
    char *commit_msg = "Added test file";
    commit_t *new_commit = commit_make(staging, commit_msg);
    assert(new_commit != NULL);
    assert(strcmp(new_commit->message, commit_msg) == 0);
    assert(strlen(new_commit->hash) > 0);
    
    // Проверяем, что файл действительно числится в коммите
    assert(commit_check_file_exists(new_commit, filename) == 1);
    
    printf("PASSED\n");
}

// 3. Тест проверки существования файла
void test_check_file_exists() {
    printf("[3/5] Тест проверки наличия файла (commit_check_file_exists)... ");
    
    commit_t *root = commit_init_repo();
    commit_t *c1 = commit_add_file(root, "file1.txt", "data");
    commit_make(c1, "msg");
    
    assert(commit_check_file_exists(c1, "file1.txt") == 1);
    assert(commit_check_file_exists(c1, "non_existent.txt") == 0);
    assert(commit_check_file_exists(root, "file1.txt") == 0); // В корневом коммите файла быть не должно
    
    printf("PASSED\n");
}

// 4. Тест чтения содержимого файла
void test_get_file_content() {
    printf("[4/5] Тест чтения содержимого (commit_get_file_content)... ");
    
    commit_t *root = commit_init_repo();
    char *content = "Secret Data 123";
    commit_t *c1 = commit_add_file(root, "secret.txt", content);
    commit_make(c1, "Added secret");
    
    char *read_content = commit_get_file_content(c1, "secret.txt");
    assert(read_content != NULL);
    assert(strcmp(read_content, content) == 0);
    
    free(read_content); // Очищаем память после чтения
    printf("PASSED\n");
}

// 5. Тест удаления файла (Path Copying)
void test_remove_file() {
    printf("[5/5] Тест удаления файла (commit_remove_file)... ");
    
    commit_t *root = commit_init_repo();
    
    // Создаем коммит с двумя файлами
    commit_t *c1 = commit_add_file(root, "keep.txt", "keep me");
    commit_make(c1, "add keep.txt");
    
    commit_t *c2 = commit_add_file(c1, "delete.txt", "delete me");
    commit_make(c2, "add delete.txt");
    
    assert(commit_check_file_exists(c2, "keep.txt") == 1);
    assert(commit_check_file_exists(c2, "delete.txt") == 1);
    
    // Удаляем один файл
    commit_t *c3 = commit_remove_file(c2, "delete.txt");
    commit_make(c3, "removed delete.txt");
    
    // В новом коммите должен остаться только keep.txt
    assert(commit_check_file_exists(c3, "keep.txt") == 1);
    assert(commit_check_file_exists(c3, "delete.txt") == 0);
    
    // УБЕДИМСЯ, что прошлый коммит (c2) не сломался и файл там все еще есть!
    assert(commit_check_file_exists(c2, "delete.txt") == 1);
    
    printf("PASSED\n");
}

int main() {
    printf("======================================\n");
    printf("ЗАПУСК UNIT-ТЕСТОВ CORE.C\n");
    printf("======================================\n");
    
    test_init_repo();
    test_add_and_make_commit();
    test_check_file_exists();
    test_get_file_content();
    test_remove_file();
    
    printf("======================================\n");
    printf("ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!\n");
    printf("======================================\n");
    
    return 0;
}
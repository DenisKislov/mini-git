#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "core.h"
// Убедись, что у тебя есть memory.h с объявлениями твоих функций, 
// или просто скопируй их прототипы сюда:
void commit_count_objects(commit_t *commit, int *cnt_com, int *cnt_fil);
void commit_show_memory_saving(commit_t *commit);

// 1. Тест правильного подсчета уникальных объектов
void test_count_objects() {
    printf("[1/2] Тест подсчета уникальных объектов (commit_count_objects)... ");
    
    // Создаем корень
    commit_t *root = commit_init_repo();
    
    // Создаем коммит 1 (один файл)
    commit_t *c1 = commit_add_file(root, "file1.txt", "Data 1");
    commit_make(c1, "Commit 1");
    
    int u_com = 0, u_fil = 0;
    commit_count_objects(c1, &u_com, &u_fil);
    
    // Всего: 2 коммита (root, c1) и 1 уникальный файл
    assert(u_com == 2);
    assert(u_fil == 1);
    
    // Создаем коммит 2 (добавляем еще один файл)
    // Теперь в c2 лежит ДВА файла: file1.txt (старый) и file2.txt (новый)
    commit_t *c2 = commit_add_file(c1, "file2.txt", "Data 2");
    commit_make(c2, "Commit 2");
    
    commit_count_objects(c2, &u_com, &u_fil);
    
    // Всего: 3 коммита (root, c1, c2)
    // Всего уникальных файлов: 2
    // Если бы не было экономии памяти, файлов было бы 1 (в c1) + 2 (в c2) = 3 файла.
    assert(u_com == 3);
    assert(u_fil == 2);
    
    printf("PASSED\n");
}

// 2. Тест вывода функции в консоль
void test_show_memory() {
    printf("[2/2] Тест вывода статистики (commit_show_memory_saving)...\n");
    
    commit_t *root = commit_init_repo();
    commit_t *c1 = commit_add_file(root, "script.c", "int main() {}");
    commit_make(c1, "Add script");
    
    commit_t *c2 = commit_add_file(c1, "readme.txt", "hello");
    commit_make(c2, "Add readme");

    // Вызываем функцию, чтобы убедиться, что ничего не падает (нет SegFault) 
    // и данные выводятся красиво
    printf("\n--- ОЖИДАЕМЫЙ ВЫВОД ПРОГРАММЫ ---\n");
    commit_show_memory_saving(c2);
    printf("---------------------------------\n");
    
    printf("PASSED\n");
}

int main() {
    printf("======================================\n");
    printf("ЗАПУСК UNIT-ТЕСТОВ МОДУЛЯ MEMORY.C\n");
    printf("======================================\n");
    
    test_count_objects();
    test_show_memory();
    
    printf("======================================\n");
    printf("ВСЕ ТЕСТЫ ПАМЯТИ УСПЕШНО ПРОЙДЕНЫ!\n");
    printf("======================================\n");
    
    return 0;
}
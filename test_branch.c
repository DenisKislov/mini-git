#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "core.h"
#include "branch.h"

// Даем тестам доступ к глобальным переменным из твоего branch.c
extern branch_t branch_table[100];
extern int branch_count;
extern commit_t *current_head;
extern char active_branch[50];

// Вспомогательная функция для сброса состояния (чтобы тесты не влияли друг на друга)
void reset_branch_state() {
    branch_count = 0;
    current_head = NULL;
    strcpy(active_branch, "");
}

// 1. Тест создания веток и получения головы
void test_branch_creation() {
    printf("[1/3] Тест создания веток (branch_create & branch_get_head)... ");
    reset_branch_state();
    
    commit_t *root = commit_init_repo();
    
    // Создаем ветки
    branch_create(root, "master");
    branch_create(root, "feature1");
    
    assert(branch_count == 2);
    assert(strcmp(branch_table[0].name, "master") == 0);
    assert(strcmp(branch_table[1].name, "feature1") == 0);
    
    // Проверяем, что обе ветки указывают на root
    assert(branch_get_head("master") == root);
    assert(branch_get_head("feature1") == root);
    
    printf("PASSED\n");
}

// 2. Тест переключения и обновления активной ветки
void test_branch_checkout_and_update() {
    printf("[2/3] Тест переключения веток (branch_checkout & branch_update_active)... ");
    reset_branch_state();
    
    commit_t *root = commit_init_repo();
    branch_create(root, "master");
    branch_create(root, "dev");
    
    // Имитируем переключение на ветку dev
    commit_t *switched = branch_checkout(root, "dev");
    assert(switched == root);
    assert(strcmp(active_branch, "dev") == 0);
    assert(current_head == root);
    
    // Создаем новый коммит и "двигаем" ветку dev вперед
    commit_t *new_commit = commit_add_file(root, "new_file.txt", "data");
    commit_make(new_commit, "update dev");
    
    branch_update_active(new_commit);
    
    // Проверяем, что ветка dev сдвинулась, а master осталась на месте
    assert(branch_get_head("dev") == new_commit);
    assert(branch_get_head("master") == root);
    
    printf("PASSED\n");
}

// 3. Тест слияния веток (Merge)
void test_branch_merge() {
    printf("[3/3] Тест слияния веток (branch_merge)... ");
    reset_branch_state();
    
    commit_t *root = commit_init_repo();
    
    // Создаем две разные истории
    commit_t *c1 = commit_add_file(root, "file_A.txt", "Data A");
    commit_make(c1, "Commit A");
    
    commit_t *c2 = commit_add_file(root, "file_B.txt", "Data B");
    commit_make(c2, "Commit B");
    
    // Сливаем c1 и c2
    commit_t *merged = branch_merge(c1, c2);
    
    assert(merged != NULL);
    // Проверяем, что в итоговом коммите есть ОБА файла
    assert(commit_check_file_exists(merged, "file_A.txt") == 1);
    assert(commit_check_file_exists(merged, "file_B.txt") == 1);
    
    // Проверяем правильность родителя (он должен указывать на commit_1)
    assert(merged->parent == c1);
    
    printf("PASSED\n");
}

int main() {
    printf("======================================\n");
    printf("ЗАПУСК UNIT-ТЕСТОВ МОДУЛЯ BRANCH.C\n");
    printf("======================================\n");
    
    test_branch_creation();
    test_branch_checkout_and_update();
    test_branch_merge();
    
    printf("======================================\n");
    printf("ВСЕ ТЕСТЫ ВЕТВЛЕНИЯ УСПЕШНО ПРОЙДЕНЫ!\n");
    printf("======================================\n");
    
    return 0;
}
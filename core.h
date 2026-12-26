#ifndef CORE_H
#define CORE_H

typedef struct file_node_t {
    char *name;
    char *address;
    char hash[41];
    struct file_node_t *next; 
} file_node_t;  

typedef struct commit_t {
    char *message;
    char hash[41];
    char date[50];
    file_node_t *files;     
    struct commit_t *parent;
} commit_t;

commit_t* commit_init_repo(void);
commit_t* commit_add_file(commit_t* current_commit, char* file_way, char* content);
commit_t* commit_make(commit_t* staging_commit, char* message);
commit_t* commit_remove_file(commit_t* commit_t, char* path);

int       commit_check_file_exists(commit_t* commit_t, char* path);
void      commit_print_history(commit_t* current_commit);
commit_t* commit_find_hash(commit_t* current_commit, char* hash_com);
void      commit_print_files(commit_t* current_commit, char* hash_com);
void      commit_print_info(commit_t* commit_t);
char* commit_get_file_content(commit_t* files_commit, char* files_name);

#endif
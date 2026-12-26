#ifndef MEMORY_H
#define MEMORY_H
#include "core.h"

void commit_count_objects(commit_t* commit, int *cnt_com, int *cnt_fil);
void commit_show_memory_saving(commit_t* commit);

#endif
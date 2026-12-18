#ifndef COMMON_INCLUDE_H
#define COMMON_INCLUDE_H

#include "tree/tree.h"
#include "utils/utils.h"

const int max_var_amount = 256;

struct hash_table_t
{
    size_t size;
    hash_t hashes[max_var_amount];
};

// struct func_t
// {
//     hash_t var_hashes[max_var_amount];
//     size_t stack_size;
// }

struct syntax_analizer_t
{
    hash_table_t var_table;
    hash_table_t func_table;
    tree_node_t **lexs;
    size_t p;
};

int find_variable( hash_table_t table, char *var_name );

#endif

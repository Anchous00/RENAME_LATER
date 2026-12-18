#ifndef BACKEND_H
#define BACKEND_H

#include "../common_include.h"

// tree_node_t* parse_AST_from_file( const char *file_name );
// tree_node_t* parse_node( char **str );

void generate_asm_code( tree_node_t *root, hash_table_t hash_table );
void generate_functions( tree_node_t *node, FILE *file, hash_table_t hash_table );
void translate_node( tree_node_t *node, FILE *file, hash_table_t hash_table );

#endif

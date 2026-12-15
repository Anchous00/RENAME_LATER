#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "../tree/tree.h"
#include "../utils/utils.h"

tree_node_t* GetG( tree_node_t **lexs);
tree_node_t* GetOperators( tree_node_t **lexs, size_t *p );
tree_node_t* GetOperator( tree_node_t **lexs, size_t *p );
tree_node_t* GetA( tree_node_t **lexs, size_t *p );
tree_node_t* GetIf( tree_node_t **lexs, size_t *p );
tree_node_t* GetE( tree_node_t **lexs, size_t *p );
tree_node_t* GetT( tree_node_t **lexs, size_t *p );
tree_node_t* GetF( tree_node_t **lexs, size_t *p );
tree_node_t* GetP( tree_node_t **lexs, size_t *p );
tree_node_t* GetOperand( tree_node_t **lexs, size_t *p );
tree_node_t* GetV( tree_node_t **lexs, size_t *p );
tree_node_t* GetN( tree_node_t **lexs, size_t *p );

void SyntaxError( const char *expected, tree_node_t **lexs, size_t *p);
int  prepare_str( char *str );
tree_node_t** analize_lexems( int len, char *str );

struct names_table_t
{
    size_t size;
    char **names;
};

struct syntax_analizer_t
{
    names_table_t names_table;
    tree_node_t **lexs;
};

const int max_var_name_len = 256;

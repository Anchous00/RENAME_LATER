#ifndef FRONTEND_H
#define FRONTEND_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "../common_include.h"

const int max_var_name_len = 256;

tree_node_t* GetG               ( syntax_analizer_t *analizer );
tree_node_t* GetOperators       ( syntax_analizer_t *analizer );
tree_node_t* GetOperator        ( syntax_analizer_t *analizer );
tree_node_t* GetFuncDeclaration ( syntax_analizer_t *analizer );
tree_node_t* GetParams          ( syntax_analizer_t *analizer );
tree_node_t* GetParametr        ( syntax_analizer_t *analizer );
tree_node_t* GetReturn          ( syntax_analizer_t *analizer );
tree_node_t* GetVarDeclaration  ( syntax_analizer_t *analizer );
tree_node_t* GetA               ( syntax_analizer_t *analizer );
tree_node_t* GetOut             ( syntax_analizer_t *analizer );
tree_node_t* GetIf              ( syntax_analizer_t *analizer );
tree_node_t* GetC               ( syntax_analizer_t *analizer );
tree_node_t* GetE               ( syntax_analizer_t *analizer );
tree_node_t* GetT               ( syntax_analizer_t *analizer );
tree_node_t* GetF               ( syntax_analizer_t *analizer );
tree_node_t* GetP               ( syntax_analizer_t *analizer );
tree_node_t* GetOperand         ( syntax_analizer_t *analizer );
tree_node_t* GetV               ( syntax_analizer_t *analizer );
tree_node_t* GetN               ( syntax_analizer_t *analizer );
tree_node_t* GetFuncCall        ( syntax_analizer_t *analizer );
tree_node_t* GetArgs            ( syntax_analizer_t *analizer );

bool check_node( tree_node_t *node, type_t type, tree_elem_t value );

void SyntaxError( const char *expected, syntax_analizer_t *analizer );
int  prepare_str( char *str );
tree_node_t** analize_lexems( int len, char *str );


#endif

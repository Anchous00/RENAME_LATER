#ifndef TREE_H
#define TREE_H

#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "../log/logger.h"
#include "DSL.h"

enum type_t
{
    VAR = 0,
    NUM = 1,
    OP  = 2,
    FUNC = 3
};

enum op_t
{
    ADD     = '+',
    SUB     = '-',
    MUL     = '*',
    DIV     = '/',
    SIN     = 'nis',
    ASS     = '=', //   assignment
    BRO     = '(', //   bracket open
    BRC     = ')', //   bracket closed
    EOC     = '$', //   end of code
    EOO     = ';', //   end of assignment
    OPT     = 'tpo',//   operator
    OUT     = 'tuo',
    IF      = 'fi',
    VAR_D   = 'rav',
    EQAL    = '~',
    MORE    = 'erom',
    LESS    = 'ssel',
    FUNC_D  = 'cnuf',
    PARAM   = 'mrp',
    CALL    = 'llac',
    COMA    = ',',
    ARG     = 'gra',
    RET     = 'ter'
};

union tree_elem_t
{
    int num;
    op_t op;
    char *var;
};

struct tree_node_t
{
    type_t type;
    tree_elem_t value;
    tree_node_t *left, *right;
};


void link_node   ( tree_node_t **node, tree_elem_t value);
void destroy_node( tree_node_t **node                   );
tree_node_t* new_node( type_t type, tree_elem_t val, tree_node_t *left, tree_node_t *right );
tree_node_t* node_copy( tree_node_t *node );


void tree_draw_graph( tree_node_t *root                           );
bool draw_node      ( tree_node_t *node, FILE *graph, size_t rank );
void show_tree( tree_node_t *root );
void show_forest( tree_node_t **les, int len );

void save_tree( tree_node_t *root, const char *filename );
void save_node( tree_node_t *node, FILE *file           );

void print_node_value( const tree_node_t *node );

#endif

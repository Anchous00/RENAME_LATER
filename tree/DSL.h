#ifndef DSL_H
#define DSL_H

#define _NUM(X)     new_node(NUM, (tree_elem_t){.num = (X)}, NULL, NULL)
#define _VAR(X)     new_node(VAR, (tree_elem_t){.var = strdup(X)}, NULL, NULL)

#define _ADD(X, Y)  new_node(OP,  (tree_elem_t){.op  = ADD}, (X), (Y))
#define _SUB(X, Y)  new_node(OP,  (tree_elem_t){.op  = SUB}, (X), (Y))
#define _MUL(X, Y)  new_node(OP,  (tree_elem_t){.op  = MUL}, (X), (Y))
#define _DIV(X, Y)  new_node(OP,  (tree_elem_t){.op  = DIV}, (X), (Y))
#define _POW(X, Y)  new_node(OP,  (tree_elem_t){.op  = POW}, (X), (Y))

#define _SIN(X)     new_node(OP,  (tree_elem_t){.op  = SIN}, NULL, (X))
#define _MINUS(X)   new_node(OP,  (tree_elem_t){.op  = SUB}, NULL, (X))
#define _OUT(X)     new_node(OP,  (tree_elem_t){.op  = OUT}, NULL, (X))

#define _ASS(X, Y)  new_node(OP,  (tree_elem_t){.op  = ASS}, (X), (Y))
#define _IF(X, Y)   new_node(OP,  (tree_elem_t){.op  = IF }, (X), (Y))
// #define _COS(X)     new_node(OP,  (tree_elem_t){.op  = COS}, NULL, (X))
// #define _LN(X)      new_node(OP,  (tree_elem_t){.op  = LN }, NULL, (X))
// #define _SH(X)      new_node(OP,  (tree_elem_t){.op  = SH }, NULL, (X))
// #define _CH(X)      new_node(OP,  (tree_elem_t){.op  = CH }, NULL, (X))
#define _BRO()      new_node(OP,  (tree_elem_t){.op  = BRO}, NULL, NULL)
#define _BRC()      new_node(OP,  (tree_elem_t){.op  = BRC}, NULL, NULL)

#define _OPT(OPERATOR, NEXT) new_node(OP,  (tree_elem_t){.op  = OPT}, (OPERATOR), (NEXT))

#define _EOO()      new_node(OP,  (tree_elem_t){.op  = EOO}, NULL, NULL)
#define _EOC()      new_node(OP,  (tree_elem_t){.op  = EOC}, NULL, NULL)

#define _DR     diff(node->right)
#define _DL     diff(node->left)
#define _CR     node_copy(node->right)
#define _CL     node_copy(node->left)

#endif

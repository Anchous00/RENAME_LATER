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


#define _VARD(X)    new_node(OP,  (tree_elem_t){.op  = VAR_D}, NULL, (X))
#define _OUT(X)     new_node(OP,  (tree_elem_t){.op  = OUT}, NULL, (X))
#define _ASS(X, Y)  new_node(OP,  (tree_elem_t){.op  = ASS}, (X), (Y))
#define _IF(X, Y)   new_node(OP,  (tree_elem_t){.op  = IF }, (X), (Y))

#define _EQAL(X, Y)   new_node(OP,  (tree_elem_t){.op  = EQAL }, (X), (Y))
#define _LESS(X, Y)   new_node(OP,  (tree_elem_t){.op  = LESS }, (X), (Y))
#define _MORE(X, Y)   new_node(OP,  (tree_elem_t){.op  = MORE }, (X), (Y))

#define _BRO()      new_node(OP,  (tree_elem_t){.op  = BRO}, NULL, NULL)
#define _BRC()      new_node(OP,  (tree_elem_t){.op  = BRC}, NULL, NULL)

#define _OPT(OPERATOR, NEXT) new_node(OP,  (tree_elem_t){.op  = OPT}, (OPERATOR), (NEXT))

#define _EOO()      new_node(OP,  (tree_elem_t){.op  = EOO}, NULL, NULL)
#define _EOC()      new_node(OP,  (tree_elem_t){.op  = EOC}, NULL, NULL)

#define _FUNCD(PARAMS, BODY)new_node(OP,  (tree_elem_t){.op  = FUNC_D}, (PARAMS), (BODY))

#define _DR     diff(node->right)
#define _DL     diff(node->left)
#define _CR     node_copy(node->right)
#define _CL     node_copy(node->left)

#endif

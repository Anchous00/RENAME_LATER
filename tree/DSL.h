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


#define _VARD(X, Y)    new_node(OP,  (tree_elem_t){.op  = VAR_D}, (X), (Y))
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

#define _FUNC(X, Y, Z)      new_node(FUNC,(tree_elem_t){.var = strdup(X)}, (Y), (Z))
#define _FUNCD(X)           new_node(OP,  (tree_elem_t){.op  = FUNC_D}, NULL, (X))
#define _PARAM(NEXT, PRM)   new_node(OP,  (tree_elem_t){.op  = PARAM }, (NEXT), (PRM))
#define _RET(X)             new_node(OP, (tree_elem_t) {.op = RET}, NULL, (X))

#define _CALL(NAME, ARGS)   new_node(OP, (tree_elem_t){.op = CALL}, (NAME), (ARGS))
#define _COMA()             new_node(OP, (tree_elem_t){.op = COMA}, NULL, NULL)
#define _ARG(NEXT, ARGS)    new_node(OP, (tree_elem_t){.op = ARG},  (NEXT), (ARGS))

#endif

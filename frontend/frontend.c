#include "frontend.h"

bool check_node( tree_node_t *node, type_t type, tree_elem_t value )
{
    if (node->type == type)
    {
        switch (type)
        {
            case NUM:
                return value.num == node->value.num;
            case OP:
           // printf("comparing %c %c, res %d\n", value.op, node->value.op, value.op == node->value.op);
                return value.op == node->value.op;
            case VAR:
                return !strcmp(node->value.var, value.var);
            default:
                break;
        }
    }

    return false;
}

int find_variable( hash_table_t hash_table, char *var_name )
{
    //printf("var name %s\n", var_name);
    hash_t hash = djb2(var_name, strlen(var_name));
    for (int i = 0; i < (int)hash_table.size; i++)
        if (hash == hash_table.hashes[i])
            return i;
    return -1;
}

tree_node_t* GetG( syntax_analizer_t *analizer )
{
    analizer->p = 0;
    tree_node_t *val = GetOperators(analizer);
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = EOC}))
        return val;
    SyntaxError("$", analizer);

    return 0;
}

tree_node_t* GetOperators( syntax_analizer_t *analizer )
{
    tree_node_t *node = NULL;
    tree_node_t *node_tmp = NULL;
    while ((node_tmp = GetOperator(analizer)) != NULL)
    {
        node = _OPT(node, node_tmp);
    }

    return node;
}

tree_node_t* GetOperator( syntax_analizer_t *analizer )
{
    tree_node_t *node = GetA(analizer);
    if (node == NULL)
    {
        node = GetIf(analizer);
        if (node == NULL)
        {
            node = GetOut(analizer);
            if (node == NULL)
            {
                node = GetVarDeclaration(analizer);
                if (node == NULL)
                {
                    node = GetFuncDeclaration(analizer);
                    if (node == NULL)
                        return GetReturn(analizer);
                }
            }
        }
    }

    return node;
}

tree_node_t* GetFuncDeclaration( syntax_analizer_t *analizer )
{
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = FUNC_D}))
        return NULL;
    analizer->p++;

    if (analizer->lexs[analizer->p]->type == VAR)
    {
        if (find_variable(analizer->var_table, analizer->lexs[analizer->p]->value.var) != -1)
        {
            printf("Syntax error: double declaration of function %s", analizer->lexs[analizer->p]->value.var);
        }
        analizer->var_table.hashes[analizer->var_table.size++] = djb2(analizer->lexs[analizer->p]->value.var, strlen(analizer->lexs[analizer->p]->value.var));
    }
    char *name = analizer->lexs[analizer->p]->value.var;
    analizer->p++;
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
        SyntaxError("(", analizer);
    analizer->p++;

    tree_node_t *params = GetParams(analizer);

    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
        SyntaxError(")", analizer);
    analizer->p++;
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
        SyntaxError("(", analizer);
    analizer->p++;

    tree_node_t *body = GetOperators(analizer);

    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
        SyntaxError(")", analizer);
    analizer->p++;

    return _FUNCD(_FUNC(name, params, body));
}

tree_node_t* GetParams( syntax_analizer_t *analizer )
{
    tree_node_t *p1 = GetParametr(analizer);
    if (p1 == NULL)
        return p1;

    while (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = COMA}))
    {
        analizer->p++;
        tree_node_t *param = GetParametr(analizer);
        if (param == NULL)
            SyntaxError("function parametr", analizer);
        p1 = _PARAM(p1, param);
    }

    return p1;
}

tree_node_t* GetParametr( syntax_analizer_t *analizer )
{
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = VAR_D}))
        return NULL;
    analizer->p++;
    if (analizer->lexs[analizer->p]->type == VAR)
    {
        if (find_variable(analizer->var_table, analizer->lexs[analizer->p]->value.var) != -1)
        {
            printf("Syntax error: double declaration of variable %s", analizer->lexs[analizer->p]->value.var);
        }
        analizer->var_table.hashes[analizer->var_table.size++] = djb2(analizer->lexs[analizer->p]->value.var, strlen(analizer->lexs[analizer->p]->value.var));
        //return _VARD(NULL, GetV(analizer));
        return GetV(analizer);
    }
    SyntaxError("variable declaration", analizer);

    return NULL;
}

tree_node_t* GetFuncCall( syntax_analizer_t *analizer )
{
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = CALL}))
        return NULL;
    analizer->p++;

    if (analizer->lexs[analizer->p]->type != VAR)
        SyntaxError("function name", analizer);
    if (find_variable(analizer->var_table, analizer->lexs[analizer->p]->value.var) == -1)
    {
        SyntaxError("declared function", analizer);
    }
    tree_node_t *name = _VAR(analizer->lexs[analizer->p++]->value.var);

    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
        SyntaxError("(", analizer);
    analizer->p++;

    tree_node_t *args = GetArgs(analizer);

    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
        SyntaxError(")", analizer);
    analizer->p++;

    return _CALL(name, args);
}

tree_node_t* GetArgs( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
        return NULL;

    tree_node_t *args = GetC(analizer);
    while (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = COMA}))
    {
        analizer->p++;
        tree_node_t *arg = GetC(analizer);
        args = _ARG(args, arg);
    }
    return args;
}

tree_node_t* GetVarDeclaration( syntax_analizer_t *analizer )
{
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = VAR_D}))
        return NULL;
    analizer->p++;
    if (analizer->lexs[analizer->p]->type == VAR)
    {
        if (find_variable(analizer->var_table, analizer->lexs[analizer->p]->value.var) != -1)
        {
            printf("Syntax error: double declaration of variable %s", analizer->lexs[analizer->p]->value.var);
        }
        analizer->var_table.hashes[analizer->var_table.size++] = djb2(analizer->lexs[analizer->p]->value.var, strlen(analizer->lexs[analizer->p]->value.var));
        return _VARD(NULL, GetA(analizer));
    }
    SyntaxError("variable declaration", analizer);

    return NULL;
}

tree_node_t* GetA( syntax_analizer_t *analizer )
{
    tree_node_t *lval = GetV(analizer);
    if (lval == NULL)
        return NULL;
    if (find_variable(analizer->var_table, lval->value.var) == -1)
    {
        SyntaxError("declared variable", analizer);
    }
    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = ASS}))
        return NULL;

    analizer->p++;

    tree_node_t *rval = GetC(analizer);

    if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = EOO}))
        return NULL;

    analizer->p++;

    return _ASS(lval, rval);
}

tree_node_t* GetReturn( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = RET}))
    {
        analizer->p++;
        return _RET(GetP(analizer));
    }
    return NULL;
}

tree_node_t* GetOut( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = OUT}))
    {
        analizer->p++;
        return _OUT(GetP(analizer));
    }
    return NULL;
}

tree_node_t* GetIf( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = IF}))
    {
        analizer->p++;
        if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
        {
            analizer->p++;
            tree_node_t *condition = GetC(analizer);
            if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
            {
                analizer->p++;
                if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
                {
                    analizer->p++;
                    tree_node_t *statement = GetOperators(analizer);
                    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
                    {
                        analizer->p++;
                        return _IF(condition, statement);
                    }
                    SyntaxError(")", analizer);
                }
                SyntaxError("(", analizer);
            }
            SyntaxError(")", analizer);
        }
        SyntaxError("(", analizer);
    }

    return NULL;
}

tree_node_t* GetC( syntax_analizer_t *analizer )
{
    tree_node_t *val = NULL;
    val = GetE(analizer);

    while (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = MORE})||
           check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = LESS})||
           check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = EQAL}))
    {
        int sign = 0;
        if (analizer->lexs[analizer->p]->value.op == MORE)
            sign = 1;
        else if (analizer->lexs[analizer->p]->value.op == LESS)
            sign = -1;
        analizer->p++;

        tree_node_t *val2 = GetE(analizer);
        tree_node_t *V = NULL;

        if (sign == 1)
            V = _MORE(val, val2);
        else if (sign == -1)
            V = _LESS(val, val2);
        else
            V = _EQAL(val, val2);
        val = V;
    }

    return val;
}

tree_node_t* GetE( syntax_analizer_t *analizer )
{
    tree_node_t *val = NULL;
    val = GetT(analizer);

    while (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = ADD})||
           check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = SUB}))
    {
        int sign = 0;
        if (analizer->lexs[analizer->p]->value.op == ADD)
            sign = 1;
        else if (analizer->lexs[analizer->p]->value.op == SUB)
            sign = -1;
        analizer->p++;

        tree_node_t *val2 = GetT(analizer);
        tree_node_t *V = NULL;

        if (sign == 1)
            V = _ADD(val, val2);
        else if (sign == -1)
            V = _SUB(val, val2);
        val = V;
    }

    return val;
}

tree_node_t* GetT( syntax_analizer_t *analizer )
{
    tree_node_t *val = NULL;
    val = GetF(analizer);
    while (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = MUL}) ||
           check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = DIV}))
    {
        int op = 0;
        if (analizer->lexs[analizer->p]->value.op == MUL)
            op = 1;
        else if (analizer->lexs[analizer->p]->value.op == DIV)
            op = -1;
        analizer->p++;
        tree_node_t *val2 = GetF(analizer);
        tree_node_t *V = NULL;

        if (op == 1)
            V = _MUL(val, val2);
        else if (op == -1)
            V = _DIV(val, val2);
        val = V;
    }

    return val;
}

tree_node_t* GetF( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = SUB}))
    {
        analizer->p++;
        return _MINUS(GetP(analizer));
    }
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = SIN}))
    {
        analizer->p++;
        return _SIN(GetP(analizer));
    }


    return GetP(analizer);
}

tree_node_t* GetP( syntax_analizer_t *analizer )
{
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = CALL}))
        return GetFuncCall(analizer);

    tree_node_t *val = NULL;
    if (check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRO}))
    {
        analizer->p++;
        val = GetC(analizer);
        if (!check_node(analizer->lexs[analizer->p], OP, tree_elem_t{.op = BRC}))
        {
            SyntaxError(")", analizer);
        }
        analizer->p++;
    }
    else
    {
        val = GetOperand(analizer);
    }

    return val;
}

tree_node_t* GetOperand( syntax_analizer_t *analizer )
{
    tree_node_t *node = GetV(analizer);
    if (node == NULL)
    {
        node = GetN(analizer);
        if (node == NULL)
            SyntaxError("variable name or numeric constant", analizer);
    }
    return node;
}

tree_node_t* GetV( syntax_analizer_t *analizer )
{
    if (analizer->lexs[analizer->p]->type == VAR)
        return _VAR(analizer->lexs[analizer->p++]->value.var);

    return NULL;
}

tree_node_t* GetN( syntax_analizer_t *analizer )
{
    if (analizer->lexs[analizer->p]->type == NUM)
        return _NUM(analizer->lexs[analizer->p++]->value.num);

    return NULL;
}

void SyntaxError( const char *expected, syntax_analizer_t *analizer )
{
    printf("ERROR: expected %s, got <> on  pos %zu\n", expected, analizer->p);
    printf("node type %d value ", analizer->lexs[analizer->p]->type);
    print_node_value(analizer->lexs[analizer->p]);

    exit(0);
}

int prepare_str( char *str )
{
    int i = 0, j = 0, len = 0, is_variable = 0, is_number = 0;

    if (strchr(str, '$') == NULL)
    {
        printf("ERROR: can't find terminal symbol <$>\n");
        exit(0);
    }

    while (str[i] != '\0')
    {
        if (str[i] == '#')
        {
            do i++;
            while (str[i] != '#');
            i++;
        }
        if (is_alpha(str[i]) && !is_variable)
        {
            //printf("token %d %c\n", len, str[i]);
            len++;
            is_variable = 1;
        }
        else if (is_variable && (!isalpha(str[i]) && !isdigit(str[i])))
        {
            is_variable = 0;
        }
        if (isdigit(str[i]) && !is_number)
        {
             len++;
             is_number = 1;
        }
        if (is_number && !isdigit(str[i]))
        {
            is_number = 0;
        }
        if (!isspace(str[i]) )
        {
            str[j++] = str[i];
            //if (!is_variable) printf("token %d %c\n", len, str[i]);
            len += is_number || is_variable ? 0 : 1;
            if (str[i] == '$')
                break;
        }
        i++;
    }

    str[j] = '\0';

    return len;
}

tree_node_t** analize_lexems( int len, char *str )
{
    int i = 0, op = 0;
    tree_node_t **lexems = (tree_node_t**)malloc(len * sizeof(tree_node_t*));
    if (lexems == NULL)
        return NULL;
    while (str[i] != '$')
    {
        if (isdigit(str[i]))
        {
            int res = 0;
            while (isdigit(str[i]))
            {
                res = res * 10 + (str[i] - '0');
                i++;
            }
            lexems[op++] = _NUM(res);

            continue;
        }
        if (is_alpha(str[i]))
        {
            if (strncmp("call", str + i, 4) == 0)
            {
                lexems[op++] = _CALL(NULL, NULL);
                i += 4;
                continue;
            }
            if (strncmp("return", str + i, 6) == 0)
            {
                lexems[op++] = _RET(NULL);
                i += 6;
                continue;
            }
            if (strncmp("var", str + i, 3) == 0)
            {
                lexems[op++] = _VARD(NULL, NULL);
                i += 3;
                continue;
            }
            if (strncmp("func", str + i, 4) == 0)
            {
                lexems[op++] = _FUNCD(NULL);
                i += 4;
                continue;
            }
            if (strncmp("if(", str + i, 3) == 0)
            {
                lexems[op++] = _IF(NULL, NULL);
                i += 2;
                continue;
            }
            else if (strncmp("sin", str + i, 3) == 0)
            {
                lexems[op++] = _SIN(NULL);
                i += 3;
                continue;
            }
            else if (strncmp("out", str + i, 3) == 0)
            {
                lexems[op++] = _OUT(NULL);
                i += 3;
                continue;
            }
            else
            {
                char buffer[max_var_name_len] = {};
                int j = 0;
                buffer[j++] = str[i++];
                while (isdigit(str[i]) || isalpha(str[i]))
                {
                    buffer[j++] = str[i++];
                }
                lexems[op++] = _VAR(buffer);
                continue;
            }
        }
        switch (str[i])
        {
            case '+':
                lexems[op++] = _ADD(NULL, NULL);
                break;
            case '*':
                lexems[op++] = _MUL(NULL, NULL);
                break;
            case '-':
                lexems[op++] = _SUB(NULL, NULL);
                break;
            case '/':
                lexems[op++] = _DIV(NULL, NULL);
                break;
            case '=':
                lexems[op++] = _ASS(NULL, NULL);
                break;
            case '(':
                lexems[op++] = _BRO();
                break;
            case ')':
                lexems[op++] = _BRC();
                break;
            case ';':
                lexems[op++] = _EOO();
                break;
            case '>':
                lexems[op++] = _MORE(NULL, NULL);
                break;
            case '<':
                lexems[op++] = _LESS(NULL, NULL);
                break;
            case '~':
                lexems[op++] = _EQAL(NULL, NULL);
                break;
            case ',':
                lexems[op++] = _COMA();
                break;
            default:
                break;
        }
        i++;
    }

    lexems[op++] = _EOC();
    return lexems;
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "tree/tree.h"
#include "utils/utils.h"

tree_node_t* GetG( tree_node_t **lexs);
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

const int max_var_name_len = 256;


int main( void )
{
    FILE *input = fopen("furry.txt", "r");
    if (input == NULL)
        return 1;
    char str[256] = {};
    fscanf(input, "%[^EOF]", str);
    int len = prepare_str(str);
    printf("len %d\n", len);
    tree_node_t **lexs = analize_lexems(len, str);
    for (int i = 0; i < len; i++)
    {
        //printf("%p\n", lexems[i]);
        printf("\nnode %d type %d value ", i, lexs[i]->type);
        print_node_value(lexs[i]);
    }
    printf("\n");
    tree_node_t *root = GetG(lexs);
    show_tree(root);

    destroy_node(&root);
    for (int i = 0; i < len; i++)
        destroy_node(&lexs[i]);
    free(lexs);
    return 0;
}

tree_node_t* GetG( tree_node_t **lexs)
{
    size_t p = 0;
    tree_node_t *val = GetOperators(lexs, &p);
    if (lexs[p]->type == OP && lexs[p]->value.op == EOC)
        return val;
    SyntaxError("$", lexs, &p);

    return 0;
}

tree_node_t* GetOperators( tree_node_t **lexs, size_t *p )
{
    tree_node_t *node = GetOperator(lexs, p);

    if (node == NULL)
        SyntaxError("operator", lexs, p);

    tree_node_t *node_tmp = NULL;
    while ((node_tmp = GetOperator(lexs, p)) != NULL)
    {
        node = _OPT(node, node_tmp);
    }

    return node;
}

tree_node_t* GetOperator( tree_node_t **lexs, size_t *p )
{
    tree_node_t *node = GetA(lexs, p);
    if (node == NULL)
    {
        node = GetIf(lexs, p);
    }
    return node;
}

tree_node_t* GetA( tree_node_t **lexs, size_t *p )
{
    tree_node_t *lval = GetV(lexs, p);
    if (lval == NULL)
        return NULL;
    if (lexs[*p]->type != OP || lexs[*p]->value.op != ASS)
        return NULL;

    (*p)++;

    tree_node_t *rval = GetE(lexs, p);

    return _ASS(lval, rval);
}

tree_node_t* GetIf( tree_node_t **lexs, size_t *p )
{
    if (lexs[*p]->type == OP && lexs[*p]->value.op == IF)
    {
        (*p)++;
        if (lexs[*p]->type == OP && lexs[*p]->value.op == BRO)
        {
            (*p)++;
            tree_node_t *condition = GetE(lexs, p);
            if (lexs[*p]->type == OP && lexs[*p]->value.op == BRC)
            {
                (*p)++;
                if (lexs[*p]->value.op == BRO)
                {
                    (*p)++;
                    tree_node_t *statement = GetOperators(lexs, p);
                    if (lexs[*p]->value.op == BRC)
                    {
                        (*p)++;
                        return _IF(condition, statement);
                    }
                    SyntaxError(")", lexs, p);
                }
                SyntaxError("(", lexs, p);
            }
            SyntaxError(")", lexs, p);
        }
        SyntaxError("(", lexs, p);
    }

    return NULL;
}

tree_node_t* GetE( tree_node_t **lexs, size_t *p )
{
    tree_node_t *val = NULL;
    val = GetT(lexs, p);

    while ((lexs[*p]->type == OP && lexs[*p]->value.op == ADD) ||
           (lexs[*p]->type == OP && lexs[*p]->value.op == SUB))
    {
        int sign = 0;
        if (lexs[*p]->value.op == ADD)
            sign = 1;
        else if (lexs[*p]->value.op == SUB)
            sign = -1;
        (*p)++;

        tree_node_t *val2 = GetT(lexs, p);
        tree_node_t *V = NULL;

        if (sign == 1)
            V = new_node(OP,  (tree_elem_t){.op  = ADD}, val, val2);
        else if (sign == -1)
            V = new_node(OP,  (tree_elem_t){.op  = SUB}, val, val2);
        val = V;
    }

    return val;

}

tree_node_t* GetT( tree_node_t **lexs, size_t *p )
{
    tree_node_t *val = NULL;
    val = GetF(lexs, p);
    while ((lexs[*p]->type == OP && lexs[*p]->value.op == MUL) ||
           (lexs[*p]->type == OP && lexs[*p]->value.op == DIV))
    {
        int op = 0;
        if (lexs[*p]->value.op == MUL)
            op = 1;
        else if (lexs[*p]->value.op == DIV)
            op = -1;
        (*p)++;
        tree_node_t *val2 = GetF(lexs, p);
        tree_node_t *V = NULL;

        if (op == 1)
            V = new_node(OP,  (tree_elem_t){.op  = MUL}, val, val2);
        else if (op == -1)
            V = new_node(OP,  (tree_elem_t){.op  = DIV}, val, val2);
        val = V;
    }

    return val;
}

tree_node_t* GetF( tree_node_t **lexs, size_t *p )
{
    if (lexs[*p]->type == OP && lexs[*p]->value.op == SUB)
    {
        (*p)++;
        return _MINUS(GetP(lexs, p));
    }
    if (lexs[*p]->type == OP && lexs[*p]->value.op == SIN)
    {
        (*p)++;
        return _SIN(GetP(lexs, p));
    }

    return GetP(lexs, p);
}

tree_node_t* GetP( tree_node_t **lexs, size_t *p )
{
    tree_node_t *val = NULL;
    if (lexs[*p]->type == OP && lexs[*p]->value.op == BRO)
    {
        (*p)++;
        val = GetE(lexs, p);
        if (lexs[*p]->type != OP || lexs[*p]->value.op != BRC)
        {
            SyntaxError(")", lexs, p);
        }
        (*p)++;
    }
    else
    {
        val = GetOperand(lexs, p);
    }

    return val;
}

tree_node_t* GetOperand( tree_node_t **lexs, size_t *p )
{
    tree_node_t *node = GetV(lexs, p);
    if (node == NULL)
    {
        node = GetN(lexs, p);
        if (node == NULL)
            SyntaxError("variable name or numeric constant", lexs, p);
    }
    return node;
}

tree_node_t* GetV( tree_node_t **lexs, size_t *p )
{
    if (lexs[*p]->type == VAR)
        return _VAR(lexs[(*p)++]->value.var);

    return NULL;
}

tree_node_t* GetN( tree_node_t **lexs, size_t *p )
{
    if (lexs[*p]->type == NUM)
        return _NUM(lexs[(*p)++]->value.num);

    return NULL;
}

void SyntaxError( const char *expected, tree_node_t **lexs, size_t *p)
{
    printf("ERROR: expected %s, got <> on  pos %zu\n", expected, *p);
    printf("node type %d value ", lexs[*p]->type);
    print_node_value(lexs[*p]);
    // int i = 0;
    // printf("%s\n", str);
    // for (i = 0; i < p; i++)
    //     printf("-");
    // printf("^");
    // for (i = i + 1; i < (int)strlen(str); i++)
    //     printf("-");
    // printf("\n");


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
            printf("token %d %c\n", len, str[i]);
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
            if (!is_variable) printf("token %d %c\n", len, str[i]);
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
            default:
                break;
        }
        i++;
    }

    lexems[op++] = _EOC();
    return lexems;
}


#include "backend.h"


void generate_asm_code( tree_node_t *root, hash_table_t hash_table )
{
    FILE *output_file = fopen("code.asm", "w");
    if (output_file == NULL)
        return;
    fprintf(output_file, ";my code\n");
    translate_node(root, output_file, hash_table);
    fprintf(output_file, "HALT\n");
    generate_functions(root, output_file, hash_table);


    return;
}

void generate_functions( tree_node_t *node, FILE *file, hash_table_t hash_table )
{
    if (node == NULL)
        return;
    int index = 0;
    if (node->type == OP)
    {
        switch (node->value.op)
        {
            case FUNC_D:
                print_node_value(node);
                index = find_variable(hash_table, node->right->value.var);
                fprintf(file, ":%d\n", index);
                generate_functions(node->right->left, file, hash_table);
                translate_node(node->right->right, file, hash_table);
                break;
            case PARAM:
                generate_functions(node->left, file, hash_table);
                generate_functions(node->right, file, hash_table);
                break;
            default:
                generate_functions(node->left, file, hash_table);
                generate_functions(node->right, file, hash_table);
                break;
        }
    }
    else if (node->type == VAR)
    {
        index = find_variable(hash_table, node->value.var);
        fprintf(file, "POP [%d]\n", index);
    }

    return;
}

void translate_node( tree_node_t *node, FILE *file, hash_table_t hash_table )
{
    if (node == NULL)
        return;
    int index = 0;
    switch (node->type)
    {
        case NUM:
            fprintf(file, "PUSH %d\n", node->value.num);
            break;
        case VAR:
            index = find_variable(hash_table, node->value.var);
            fprintf(file, "PUSH [%d]\n", index);
            break;
        case OP:
            switch (node->value.op)
            {
                case ADD:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "ADD\n");
                    break;
                case MUL:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "MUL\n");
                    break;
                case DIV:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "DIV\n");
                    break;
                case SUB:
                    translate_node(node->right, file, hash_table);
                    translate_node(node->left, file, hash_table);
                    if (node->left == NULL)
                        fprintf(file, "PUSH 0\n");
                    fprintf(file, "SUB\n");
                    break;
                case ASS:
                    translate_node(node->right, file, hash_table);
                    index = find_variable(hash_table, node->left->value.var);
                    fprintf(file, "POP [%d]\n", index);
                    break;
                case OPT:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    break;
                case OUT:
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "OUT\n");
                    break;
                case IF:
                    fprintf(file, "PUSH 0\n");
                    translate_node(node->left, file, hash_table);
                    fprintf(file, "JE :%p\n", node);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, ":%p\n", node);
                    break;
                case EQAL:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "JNE :%p\n", node->left);
                    fprintf(file, "PUSH 1\n");
                    fprintf(file, "JUMP :%p\n", node->right);
                    fprintf(file, ":%p\n", node->left);
                    fprintf(file, "PUSH 0\n");
                    fprintf(file, ":%p\n", node->right);
                    break;
                case MORE:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "JA :%p\n", node->left);
                    fprintf(file, "PUSH 1\n");
                    fprintf(file, "JUMP :%p\n", node->right);
                    fprintf(file, ":%p\n", node->left);
                    fprintf(file, "PUSH 0\n");
                    fprintf(file, ":%p\n", node->right);
                    break;
                case LESS:
                    translate_node(node->left, file, hash_table);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "JB :%p\n", node->left);
                    fprintf(file, "PUSH 1\n");
                    fprintf(file, "JUMP :%p\n", node->right);
                    fprintf(file, ":%p\n", node->left);
                    fprintf(file, "PUSH 0\n");
                    fprintf(file, ":%p\n", node->right);
                    break;
                case VAR_D:
                    translate_node(node->right, file, hash_table);
                    break;
                case CALL:
                    index = find_variable(hash_table, node->left->value.var);
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "CALL :%d\n", index);
                    break;
                case ARG:
                    translate_node(node->right, file, hash_table);
                    translate_node(node->left, file, hash_table);
                    break;
                case RET:
                    translate_node(node->right, file, hash_table);
                    fprintf(file, "RET\n");
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }

    return;
}

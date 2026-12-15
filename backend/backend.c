#include "backend.h"

void generate_asm_code( tree_node_t *root )
{
    FILE *output_file = fopen("code.asm", "w");
    if (output_file == NULL)
        return;
    fprintf(output_file, ";my code\n");
    translate_node(root, output_file);
    fprintf(output_file, "HALT\n");

    return;
}

void translate_node( tree_node_t *node, FILE *file )
{
    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM:
            fprintf(file, "PUSH %d\n", node->value.num);
            break;
        case VAR:
            fprintf(file, "PUSH [%d]\n", node->value.var[0]); //FIXME -
            break;
        case OP:
            switch (node->value.op)
            {
                case ADD:
                    translate_node(node->left, file);
                    translate_node(node->right, file);
                    fprintf(file, "ADD\n");
                    break;
                case MUL:
                    translate_node(node->left, file);
                    translate_node(node->right, file);
                    fprintf(file, "MUL\n");
                    break;
                case DIV:
                    translate_node(node->left, file);
                    translate_node(node->right, file);
                    fprintf(file, "DIV\n");
                    break;
                case SUB:
                    translate_node(node->right, file);
                    translate_node(node->left, file);
                    fprintf(file, "SUB\n");
                    break;
                case ASS:
                    translate_node(node->right, file);
                    fprintf(file, "POP [%d]\n", node->left->value.var[0]);
                    break;
                case OPT:
                    translate_node(node->left, file);
                    translate_node(node->right, file);
                    break;
                case OUT:
                    translate_node(node->right, file);
                    fprintf(file, "OUT\n");
                    break;
                case IF:
                    fprintf(file, "PUSH 0\n");
                    translate_node(node->left, file);
                    fprintf(file, "JB :%p\n", node);
                    translate_node(node->right, file);
                    fprintf(file, ":%p\n", node);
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

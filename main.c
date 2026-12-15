#include "frontend/frontend.h"
#include "backend/backend.h"

int main( void )
{
    FILE *input = fopen("furry.txt", "r");
    if (input == NULL)
        return 1;
    char str[256] = {};
    fscanf(input, "%[^EOF]", str);
    int len = prepare_str(str);
    //printf("len %d\n", len);
    tree_node_t **lexs = analize_lexems(len, str);
    // for (int i = 0; i < len; i++)
    // {
    //     //printf("%p\n", lexems[i]);
    //     printf("\nnode %d type %d value ", i, lexs[i]->type);
    //     print_node_value(lexs[i]);
    // }
    //printf("\n");
    tree_node_t *root = GetG(lexs);
    save_tree(root, "AST.txt");
    show_tree(root);

    generate_asm_code(root);

    destroy_node(&root);
    for (int i = 0; i < len; i++)
        destroy_node(&lexs[i]);
    free(lexs);
    return 0;
}




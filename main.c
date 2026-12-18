#include "frontend/frontend.h"
#include "backend/backend.h"

int main( void )
{
    FILE *input = fopen("furry.txt", "r");
    if (input == NULL)
        return 1;
    char *str = NULL;
    fscanf(input, "%m[^EOF]", &str);
    int len = prepare_str(str);

    syntax_analizer_t analizer = {};
    analizer.lexs = analize_lexems(len, str);
    //show_forest(analizer.lexs, len);
    free(str);
    tree_node_t *root = GetG(&analizer);
    save_tree(root, "AST.txt");
    show_tree(root);

    generate_asm_code(root, analizer.var_table);

    destroy_node(&root);
    for (int i = 0; i < len; i++)
        destroy_node(&analizer.lexs[i]);
    free(analizer.lexs);
    return 0;
}




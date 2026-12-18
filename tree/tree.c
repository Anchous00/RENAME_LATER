#include "tree.h"
//TODO читалка + отдельно фронтенд бэкенд

tree_node_t* new_node( type_t type, tree_elem_t val, tree_node_t *left, tree_node_t *right )
{
    tree_node_t *node = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (node == NULL)
        return node;
    node->type = type;
    switch (type)
    {
        case NUM:
            node->value.num = val.num;
            break;
        case VAR:
            node->value.var = val.var;
            break;
        case FUNC:
            node->value.var = val.var;
            break;
        case OP:
            node->value.op  = val.op;
            break;
        default:
            printf("че за хуйня <%d>\n", type);
            break;
    }

    node->left  = left;
    node->right = right;

    return node;
}

tree_node_t* node_copy( tree_node_t *node )
{
    if (node == NULL)
        return NULL;
    if (node->type == OP)
        return new_node(node->type, (tree_elem_t){.op = node->value.op}, node_copy(node->left), node_copy(node->right));
    if (node->type == VAR || node->type == FUNC)
        return new_node(node->type, (tree_elem_t){.var = strdup(node->value.var)}, node_copy(node->left), node_copy(node->right));
    return new_node(node->type, node->value, node_copy(node->left), node_copy(node->right));
}

void link_node( tree_node_t **node, tree_elem_t value)
{
    *node = new_node(VAR, value, NULL, NULL);

    return;
}

__attribute__((no_sanitize_address))
void destroy_node( tree_node_t **node )
{
    if (*node == NULL)
        return;
    destroy_node(&((*node)->left));
    destroy_node(&((*node)->right));
// printf("\ndeleting node type %d val ", (*node)->type);
// print_node_value( *node );

    if ((*node)->type == VAR || (*node)->type == FUNC)
        free(*((void**)&((*node)->value)));
    free((*node));
    (*node)->value = (tree_elem_t){0};
    (*node) = NULL;

    return;
}

void save_tree( tree_node_t *root, const char *filename )
{
    FILE* save_file = fopen(filename, "w");
    if (save_file == NULL)
    {
        printf("ZZZZZOVV");
        return;
    }
    save_node(root, save_file);

    if (fclose(save_file)) printf("can't close save file\n");
    return;
}

void save_node( tree_node_t *node, FILE *file )
{
    if (node == NULL)
    {
        return;
    }
    switch (node->type)
    {
        case NUM:
            fprintf(file, "%d", node->value.num);
            break;
        case FUNC:
        case VAR:
            fprintf(file, "%s", node->value.var);
            break;
        case OP:
            fprintf(file, "%s", (char*)(&node->value.op));
            break;
        default:
            break;
    }
    fprintf(file, "(");
    save_node(node->left, file);
    save_node(node->right, file);
    fprintf(file, ")");

    return;
}

void tree_draw_graph( tree_node_t *root )
{
    time_t t = time(NULL);
    struct tm *time_info = localtime(&t);

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);  // или timespec_get(&ts, TIME_UTC)

    char time_str[64] = {};
    strftime(time_str, sizeof(time_str), "%d%m%Y%H%M%S", time_info);

    char file_path[256] = {};
    snprintf(file_path, sizeof(file_path), "reports/%s%ld.gv", time_str, ts.tv_nsec);

    FILE *graph = fopen(file_path, "w");
    if (graph == NULL)
    {
        printf("can't open graph file\n");
        return;
    }


    fprintf(graph,  "digraph Tree{\n"
                    "bgcolor=\"transparent\";\n"
                    "rankdir=TB;\n"
                    "node [shape=record, fontname=\"Courier\"];\n"
                    "edge [color=\"#4d9ae2\"];\n"
                    "splines=\"ortho\"\n"
            );

    draw_node(root, graph, 0);


    fprintf(graph, "}\n");

    if (fclose(graph))
        printf("can't close graph file\n");

    char dot_cmd[1024] = {};
    snprintf(dot_cmd, sizeof(dot_cmd), "dot -Tsvg reports/%s%ld.gv -o reports/%s%ld.svg", time_str, ts.tv_nsec, time_str, ts.tv_nsec);

    system(dot_cmd);

    LOG(myLOG_DEFAULT, "<img src=\"%s%ld.svg\" style=\"width: 100%%; height: auto;\">", time_str, ts.tv_nsec);

    return;
}

bool draw_node( tree_node_t *node, FILE *graph, size_t rank )
{
    if (graph == NULL || node == NULL)
        return 0;
    fprintf(graph, "%llu [label=\"{", (unsigned long long)node);
    switch (node->type)
    {
        case OP:
            fprintf(graph, "%s", (char*)(&node->value.op));
            break;
        case VAR:
        case FUNC:
        fprintf(graph, "%s", node->value.var);
            break;
        case NUM:
        fprintf(graph, "%d", node->value.num);
            break;
        default:
            return false;
    }
    fprintf(graph, "| type = %d | {<left> left = %llu | <right> right = %llu}}\", style=\"rounded,filled\", fillcolor=\"#4ce372\", rank=%zu];\n", node->type, (unsigned long long)node->left, (unsigned long long)node->right, rank);

    if (draw_node(node->right, graph, rank + 1))
        fprintf(graph, "%llu:right->%llu;\n", (unsigned long long)node, (unsigned long long)node->right);
    if (draw_node(node->left, graph, rank + 1))
        fprintf(graph, "%llu:left->%llu;\n", (unsigned long long)node, (unsigned long long)node->left);

    return 1;
}


void show_forest( tree_node_t **les, int len )
{
    log_file_open("reports/log.html");
    for (int i = 0; i < len; i++)
        tree_draw_graph(les[i]);
    log_file_close();

    system("xdg-open reports/log.html");

    return;
}
void show_tree( tree_node_t *root )
{
    log_file_open("reports/log.html");
    tree_draw_graph(root);
    log_file_close();

    system("xdg-open reports/log.html");

    return;
}

void print_node_value( const tree_node_t *node )
{
    switch (node->type)
    {
        case OP:
            printf("%s", &node->value.op);
            break;
        case NUM:
            printf("%d", node->value.num);
            break;
        case FUNC:
        case VAR:
            printf("%s", node->value.var);
            break;
        default:
            break;
    }
}

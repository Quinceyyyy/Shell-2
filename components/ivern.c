/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** ivern
*/

#include "../include/my.h"


static int find_tree_len(data_t *data)
{
    int p = 0;

    for (; data->user_input[p] != NULL;) {
        p++;
    }
    return p;
}

void set_to(tree_t *tree)
{
    tree->node_id = 0;
    tree->orders = NULL;
    tree->left = NULL;
    tree->right = NULL;
    tree->data = NULL;
}

static void check_seed(tree_t *tree)
{
    if (tree == NULL) {
        free(tree);
        exit(84);
    }
}

tree_t *grow_tree(data_t *data, char *line)
{
    char **lineline = my_str_to_word_array(line, ";");
    tree_t *tree = malloc(sizeof(tree_t));
    int len = find_tree_len(data);

    if (len == 1)
        return NULL;
    check_seed(tree);
    set_to(tree);
    for (int i = 0; lineline[i] != NULL; i++) {
        if (more_seps(lineline[i], my_strlen(lineline[i]))) {
            tree = create_trees(lineline[i]);
            exec_trees(tree, data);
        } else {
            handle_leaf_commands(data, lineline[i]);
        }
    }
    return tree;
}

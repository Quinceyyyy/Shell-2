/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** grow_forest
*/

#include "../include/my.h"

static void init_sappling(tree_t *leaf)
{
    if (leaf == NULL) {
        free(leaf);
        exit(84);
    }
    leaf->right = NULL;
    leaf->left = NULL;
}

tree_t *final_branch(tree_t *leaf, char *line, int sep)
{
    char *data = NULL;
    int final_len = my_strlen(line);

    leaf->data = strdup_char(line[sep]);
    leaf->right = malloc(sizeof(tree_t));
    data = my_strdup_idx(line, sep + 1, final_len);
    leaf->right->data = trim_leafs(data);
    leaf->left = malloc(sizeof(tree_t));
    data = my_strdup_idx(line, 0, sep - 1);
    leaf->left->data = trim_leafs(data);
    return leaf;
}

tree_t *simple_branch(tree_t *leaf, char *line, int sep)
{
    char *data = NULL;
    int len = my_strlen(line);

    leaf->data = strdup_char(line[sep]);
    leaf->right = malloc(sizeof(tree_t));
    data = my_strdup_idx(line, sep + 1, len);
    leaf->right->data = trim_leafs(data);
    data = my_strdup_idx(line, 0, sep - 1);
    leaf->left = create_trees(data);
    return leaf;
}

tree_t *branch_choice(tree_t *leaf, char *line, int sep)
{
    if (more_seps(line, sep)) {
        return simple_branch(leaf, line, sep);
    } else {
        return final_branch(leaf, line, sep);
    }
}

tree_t *create_trees(char *line)
{
    int sep;
    int line_len = my_strlen(line);
    tree_t *leaf = malloc(sizeof(tree_t));

    init_sappling(leaf);
    for (int i = line_len; i != 0; i--) {
        if (is_sep(line, i) == true) {
            sep = i;
            return branch_choice(leaf, line, sep);
        }
    }
    return leaf;
}
